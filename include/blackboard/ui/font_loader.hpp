#pragma once

#include <filesystem>
#include <span>
#include <vector>

#include <raylib.h>




namespace bb::ui
{




class FontLoader
{
public:
    static std::vector<int> default_variant_sizes;


    // Preserves input order; failed sizes have an empty Font at the corresponding index.
    [[nodiscard]] static std::vector<Font> load_font_variants(const std::filesystem::path& path, std::span<const int> sizes = default_variant_sizes);

    [[nodiscard]] static Font load_font(const std::filesystem::path& path, int size = 32) noexcept;
    static void unload_font(Font& font) noexcept;
};




}
