#include <blackboard/ui/components/panel.hpp>

#include <algorithm>

#include <blackboard/draw.hpp>
#include <blackboard/ui/context.hpp>




using bb::ui::Panel;




Panel::Panel(const Context& context, const Direction direction, const Vector2 position, const Vector2 size,
    const Metrics metrics) noexcept
    : Layout(direction, position, size, metrics)
{
    apply_style(context);
}


Panel::Panel(const Context& context, const Direction direction, const Metrics metrics) noexcept
    : Layout(direction, metrics)
{
    apply_style(context);
}


void Panel::apply_style(const Context& context) noexcept
{
    const auto& style = context.style.panel;
    radius = style.radius;
    color = style.color;
    outline_thickness = style.outline_thickness;
    outline_color = style.outline_color;
}


void Panel::draw_self() noexcept
{
    const auto size = box_size();
    if (size.x <= 0 || size.y <= 0)
        return;

    effect_.position = absolute_position();
    effect_.size = size;
    effect_.radius = std::clamp(radius, 0.0f, std::min(size.x, size.y) / 2);
    effect_.color = color;
    effect_.outline_thickness = outline_thickness;
    effect_.outline_color = outline_color;

    effect_.update();
    Draw::sdf_rounded_rectangle(effect_);
}
