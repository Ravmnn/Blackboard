#pragma once

#include <filesystem>
#include <span>
#include <vector>

#include <raylib.h>




namespace bb::ui
{




class ResourceLoader
{
private:
    static std::filesystem::path resources_path_;


    [[nodiscard]] static std::filesystem::path resource_path(const std::filesystem::path& subpath,
        const std::filesystem::path& stem, const char* extension);


public:
    static std::filesystem::path fonts_subpath;
    static std::filesystem::path icons_subpath;
    static std::vector<int> default_variant_sizes;


    ResourceLoader() = delete;

    // Set the resource root before loading; load resources while the graphics context is active.
    static void initialize(const std::filesystem::path& resources_path);


    // Font stems resolve to .ttf files. Variants preserve input order, with empty fonts for failed sizes.
    [[nodiscard]] static std::vector<Font> load_font_variants(const std::filesystem::path& stem, std::span<const int> sizes = default_variant_sizes);

    [[nodiscard]] static Font load_font(const std::filesystem::path& stem, int size = 32);
    static void unload_font(Font& font) noexcept;


    // Icon stems resolve to .png files. The caller owns the returned texture.
    [[nodiscard]] static Texture2D load_icon(const std::filesystem::path& stem);
    [[nodiscard]] static Texture2D load_icon(const std::filesystem::path& stem, int width, int height);
};




}
