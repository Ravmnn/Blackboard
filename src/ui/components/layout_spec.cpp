#include <blackboard/ui/layout_spec.hpp>

#include <algorithm>

#include <blackboard/ui/style.hpp>




using
bb::ui::Insets,
bb::ui::LayoutSize,
bb::ui::LayoutSpec;




Insets Insets::scaled(float scale) const noexcept
{
    return {
        std::max(0.0f, left) * scale, std::max(0.0f, top) * scale,
        std::max(0.0f, right) * scale, std::max(0.0f, bottom) * scale
    };
}


Rectangle Insets::inset(Rectangle box) const noexcept
{
    return {
        box.x + left, box.y + top,
        std::max(0.0f, box.width - left - right),
        std::max(0.0f, box.height - top - bottom)
    };
}




float LayoutSize::clamp(float length) const noexcept
{
    const float lower = std::max(0.0f, min);
    return std::clamp(length, lower, std::max(lower, max));
}


float LayoutSize::preferred(float content) const noexcept
{
    // Relative sizes need a definite parent, so only their intrinsic size contributes here.
    return clamp(policy == Policy::Fixed ? value : content);
}


float LayoutSize::resolve(float preferred, float available) const noexcept
{
    if (policy == Policy::Fill)
        return clamp(available);

    if (policy == Policy::Percent)
        return clamp(available * value);

    return preferred;
}




LayoutSpec::Animation::Animation() noexcept :
    position({}),
    size({})
{
    size.min = Vector2{};
}
