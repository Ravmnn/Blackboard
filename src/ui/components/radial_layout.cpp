#include <blackboard/ui/components/radial_layout.hpp>

#include <algorithm>
#include <cmath>




using bb::ui::RadialLayout;




RadialLayout::RadialLayout(float radius) noexcept :
    RadialLayout({ }, radius)
{
    layout.emplace();
}


RadialLayout::RadialLayout(const Vector2& position, float radius) noexcept
    : Component(position), radius(radius)
{
    clip = false;
    register_animation(this->radius);
}




Vector2 RadialLayout::intrinsic_size() const noexcept
{
    const float diameter = std::max(0.0f, radius.current) * 2;
    return { diameter, diameter };
}


void RadialLayout::arrange() noexcept
{
    const size_t count = (size_t)std::ranges::count_if(children(), [](const auto& child) { return child->participates(); });
    const auto content = content_box();
    size_t index = 0;
    for (const auto& child : children())
    {
        if (!child->participates())
            continue;

        const auto offset = get_position_for_child(*child, index++, count);
        auto slot = content;
        slot.x += offset.x;
        slot.y += offset.y;
        child->allocate(slot, Alignment::Center, Alignment::Center);

        // Keep oversized children centered on the ring even when it collapses to a point.
        const auto inner = child->spec().margin.scaled(1).inset(slot);
        auto& box = *child->allocation_;
        if (child->spec().horizontal.value_or(Alignment::Center) == Alignment::Center)
            box.x += std::min(0.0f, inner.width - box.width) / 2;
        if (child->spec().vertical.value_or(Alignment::Center) == Alignment::Center)
            box.y += std::min(0.0f, inner.height - box.height) / 2;
    }
}


Vector2 RadialLayout::get_position_for_child(Component& /* unused */, size_t index, size_t count) noexcept
{
    const float angle = 2 * PI * (float)index / (float)count;
    const float distance = std::max(0.0f, radius.current);
    return { std::cos(angle) * distance, std::sin(angle) * distance };
}
