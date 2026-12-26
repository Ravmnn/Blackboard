#include <blackboard/ui/font_loader.hpp>




using bb::ui::FontLoader;




std::vector<int> FontLoader::default_variant_sizes{
    1, 2, 3, 4, 5, 6, 7, 8,
    9, 10, 11, 12, 13, 14, 15, 16,
    17, 18, 19, 20, 21, 22, 23, 24,
    25, 26, 27, 28, 29, 30, 31, 32,
    40, 48, 56, 64, 72, 80, 90, 100, 128
};




std::vector<Font> FontLoader::load_font_variants(const std::filesystem::path& path, std::span<const int> sizes)
{
    std::vector<Font> fonts;
    fonts.reserve(sizes.size());
    for (const int size : sizes)
        fonts.push_back(load_font(path, size));

    return fonts;
}


Font FontLoader::load_font(const std::filesystem::path& path, int size) noexcept
{
    auto font = LoadFontEx(path.c_str(), size, nullptr, 0);

    if (!font.texture.id || font.texture.id == GetFontDefault().texture.id)
        return {};

    SetTextureFilter(font.texture, TEXTURE_FILTER_POINT);
    return font;
}


void FontLoader::unload_font(Font& font) noexcept
{
    if (font.texture.id && font.texture.id != GetFontDefault().texture.id)
        UnloadFont(font);

    font = {};
}
