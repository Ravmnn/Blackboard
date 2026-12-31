#include <blackboard/app/editor/document_file.hpp>

#include <cmath>
#include <cstdint>

#include <array>
#include <bit>
#include <chrono>
#include <concepts>
#include <fstream>
#include <limits>
#include <string>
#include <utility>




using
bb::editor::Document,
bb::editor::DocumentFile,
bb::editor::StrokeGeometry,
bb::editor::StrokeId,
bb::editor::StrokePoint;




namespace
{

constexpr std::array Magic = { 'B', 'B', 'R', 'D' }; // Blackboard Raw Document
constexpr std::uint32_t LegacyVersion = 1;
constexpr std::uint32_t Version = 2;

static_assert(sizeof(float) == 4 && std::numeric_limits<float>::is_iec559);


struct Binary
{
    template<std::unsigned_integral T>
    static void write(std::ostream& output, T value)
    {
        if constexpr (std::endian::native == std::endian::big)
            value = std::byteswap(value);

        output.write((const char*)&value, sizeof(value));
    }


    template<std::unsigned_integral T>
    static T read(std::istream& input)
    {
        T value = 0;
        input.read((char*)&value, sizeof(value));

        if constexpr (std::endian::native == std::endian::big)
            value = std::byteswap(value);

        return value;
    }


    static void write_color(std::ostream& output, Color color)
    {
        const unsigned char rgba[] = { color.r, color.g, color.b, color.a };
        output.write((const char*)rgba, sizeof(rgba));
    }


    static Color read_color(std::istream& input)
    {
        unsigned char rgba[4] = {};
        input.read((char*)rgba, sizeof(rgba));
        return { rgba[0], rgba[1], rgba[2], rgba[3] };
    }


    static void write_point(std::ostream& output, const StrokePoint& point)
    {
        write(output, std::bit_cast<std::uint32_t>(point.position.x));
        write(output, std::bit_cast<std::uint32_t>(point.position.y));
        write(output, std::bit_cast<std::uint32_t>(point.thickness));
        write_color(output, point.color);
        write(output, std::bit_cast<std::uint32_t>(point.outline_thickness));
        write_color(output, point.outline_color);
    }


    static StrokePoint read_point(std::istream& input)
    {
        const auto read_float = [&] { return std::bit_cast<float>(read<std::uint32_t>(input)); };
        return {
            { read_float(), read_float() },
            read_float(), read_color(input),
            read_float(), read_color(input)
        };
    }


    static bool valid(const StrokePoint& point) noexcept
    {
        return std::isfinite(point.position.x) && std::isfinite(point.position.y)
            && std::isfinite(point.thickness) && point.thickness >= 0
            && std::isfinite(point.outline_thickness) && point.outline_thickness >= 0;
    }


    static bool valid_header(StrokeId next_id, std::uint64_t count) noexcept
    {
        return count < next_id && next_id < std::numeric_limits<StrokeId>::max();
    }


    static bool valid_geometry(const StrokeGeometry geometry) noexcept
    {
        return geometry == StrokeGeometry::Legacy || geometry == StrokeGeometry::Swept;
    }


    static bool write_document(std::ostream& output, const Document& document, StrokeId next_id)
    {
        if (!valid_header(next_id, document.strokes().size()))
            return false;

        output.write(Magic.data(), Magic.size());
        write(output, Version);
        write(output, next_id);
        write(output, (std::uint64_t)document.strokes().size());

        StrokeId previous = 0;
        for (const auto& entry : document.strokes())
        {
            if (!output || entry.id <= previous || entry.id >= next_id || !valid_geometry(entry.stroke.geometry))
                return false;

            previous = entry.id;
            write(output, entry.id);
            write(output, (uint8_t)entry.stroke.geometry);
            write(output, (std::uint64_t)entry.stroke.points.size());
            for (const auto& point : entry.stroke.points)
            {
                if (!output || !valid(point))
                    return false;

                write_point(output, point);
            }
        }

        return true;
    }
};

}




std::expected<void, DocumentFile::Error> DocumentFile::save(const Document& document, const std::filesystem::path& path)
{
    // Only replace the previous document after all buffered writes have succeeded.
    auto temporary = path;
    temporary += "." + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()) + ".tmp";
    std::ofstream output(temporary, std::ios::binary | std::ios::noreplace);
    if (!output)
        return std::unexpected(Error::Io);

    const bool valid = Binary::write_document(output, document, document.next_stroke_id_);
    output.close();

    std::error_code error;
    if (valid && output)
    {
        std::filesystem::rename(temporary, path, error);
        if (!error)
            return {};
    }

    std::filesystem::remove(temporary, error);
    return std::unexpected(output && !valid ? Error::InvalidFormat : Error::Io);
}


std::expected<Document, DocumentFile::Error> DocumentFile::load(const std::filesystem::path& path)
{
    std::ifstream input(path, std::ios::binary);
    if (!input)
        return std::unexpected(Error::Io);

    const auto read_error = [&] { return std::unexpected(input.bad() ? Error::Io : Error::InvalidFormat); };
    std::array<char, Magic.size()> magic;
    input.read(magic.data(), magic.size());
    const auto version = Binary::read<std::uint32_t>(input);
    if (!input || magic != Magic)
        return read_error();
    if (version != LegacyVersion && version != Version)
        return std::unexpected(Error::UnsupportedVersion);

    Document document;
    document.next_stroke_id_ = Binary::read<StrokeId>(input);
    const auto count = Binary::read<std::uint64_t>(input);
    if (!input || !Binary::valid_header(document.next_stroke_id_, count))
        return read_error();

    // Grow only as records are read, never allocate from an untrusted count.
    StrokeId previous = 0;
    for (std::uint64_t i = 0; i < count; ++i)
    {
        const auto id = Binary::read<StrokeId>(input);
        const auto geometry = version == LegacyVersion ? StrokeGeometry::Legacy : (StrokeGeometry)Binary::read<uint8_t>(input);
        const auto point_count = Binary::read<std::uint64_t>(input);
        if (!input || id <= previous || id >= document.next_stroke_id_ || !Binary::valid_geometry(geometry))
            return read_error();

        previous = id;
        Stroke stroke{};
        stroke.geometry = geometry;
        for (std::uint64_t j = 0; j < point_count; ++j)
        {
            const auto point = Binary::read_point(input);
            if (!input || !Binary::valid(point))
                return read_error();

            stroke.points.push_back(point);
        }

        document.strokes_.push_back({ id, std::move(stroke) });
    }

    if (input.peek() != std::char_traits<char>::eof() || input.bad())
        return read_error();

    return document;
}
