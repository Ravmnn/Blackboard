#include <blackboard/ui/variable_font.hpp>

#include <cmath>
#include <limits>

#include <blackboard/ui/resource_loader.hpp>




using bb::ui::ResourceLoader, bb::ui::VariableFont;




VariableFont::~VariableFont()
{
    unload();
}


void VariableFont::load(const std::filesystem::path& stem, std::span<const int> sizes)
{
    auto variants = ResourceLoader::load_font_variants(stem, sizes);
    unload();
    variants_.swap(variants);
}


void VariableFont::unload() noexcept
{
    for (auto& font : variants_)
        ResourceLoader::unload_font(font);

    variants_.clear();
}


Font VariableFont::font_for_size(float size) const noexcept
{
    const Font* closest = nullptr;
    float closest_distance = std::numeric_limits<float>::infinity();
    for (const auto& variant : variants_)
    {
        if (!variant.texture.id || variant.baseSize <= 0)
            continue;

        const float distance = std::abs(size - (float)variant.baseSize);
        if (!closest || distance < closest_distance || (distance == closest_distance && variant.baseSize > closest->baseSize))
        {
            closest = &variant;
            closest_distance = distance;
        }
    }

    if (closest)
        return *closest;

    return GetFontDefault();
}
