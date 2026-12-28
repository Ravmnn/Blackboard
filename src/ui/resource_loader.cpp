#include <blackboard/ui/resource_loader.hpp>




using std::filesystem::path, bb::ui::ResourceLoader;




path ResourceLoader::resources_path_;
path ResourceLoader::fonts_subpath = "fonts";
path ResourceLoader::icons_subpath = "icons";

std::vector<int> ResourceLoader::default_variant_sizes{
    1, 2, 3, 4, 5, 6, 7, 8,
    9, 10, 11, 12, 13, 14, 15, 16,
    17, 18, 19, 20, 21, 22, 23, 24,
    25, 26, 27, 28, 29, 30, 31, 32,
    40, 48, 56, 64, 72, 80, 90, 100, 128
};




void ResourceLoader::initialize(const path& resources_path)
{
    resources_path_ = resources_path;
}


path ResourceLoader::resource_path(const path& subpath, const path& stem, const char* extension)
{
    if (stem.has_root_path() || !stem.has_filename() || stem.filename() == ".")
        return { };

    for (const auto& part : stem)
        if (part == "..")
            return { };

    auto file_path = resources_path_ / subpath / stem;
    file_path += extension;
    return file_path;
}




std::vector<Font> ResourceLoader::load_font_variants(const path& stem, std::span<const int> sizes)
{
    std::vector<Font> fonts;
    fonts.reserve(sizes.size());
    for (const int size : sizes)
        fonts.push_back(load_font(stem, size));

    return fonts;
}


Font ResourceLoader::load_font(const path& stem, int size)
{
    const auto file_path = resource_path(fonts_subpath, stem, ".ttf");
    if (file_path.empty() || size <= 0)
        return { };

    auto font = LoadFontEx(file_path.c_str(), size, nullptr, 0);

    if (!font.texture.id || font.texture.id == GetFontDefault().texture.id)
        return { };

    SetTextureFilter(font.texture, TEXTURE_FILTER_POINT);
    return font;
}


void ResourceLoader::unload_font(Font& font) noexcept
{
    if (font.texture.id && font.texture.id != GetFontDefault().texture.id)
        UnloadFont(font);

    font = { };
}




Texture2D ResourceLoader::load_icon(const path& stem)
{
    const auto file_path = resource_path(icons_subpath, stem, ".png");
    if (file_path.empty())
        return { };

    return LoadTexture(file_path.c_str());
}


Texture2D ResourceLoader::load_icon(const path& stem, int width, int height)
{
    if (width <= 0 || height <= 0)
        return { };

    const auto file_path = resource_path(icons_subpath, stem, ".png");
    if (file_path.empty())
        return { };

    auto image = LoadImage(file_path.c_str());
    if (!IsImageValid(image))
        return { };

    if (image.width != width || image.height != height)
        ImageResize(&image, width, height);

    const auto texture = LoadTextureFromImage(image);
    UnloadImage(image);
    return texture;
}
