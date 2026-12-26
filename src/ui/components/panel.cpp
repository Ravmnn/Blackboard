#include <blackboard/ui/components/panel.hpp>




using bb::ui::Panel;




Panel::Panel(const Direction direction, const Vector2 position, const Vector2 size, const Metrics metrics, const RoundedRectangleStyle& style) noexcept
    : Layout(direction, position, size, metrics), background({}, {}, style)
{}


Panel::Panel(const Direction direction, const Metrics metrics, const RoundedRectangleStyle& style) noexcept
    : Layout(direction, metrics), background({}, {}, style)
{}


void Panel::update_self() noexcept
{
    Layout::update_self();
    background.update_self();
    background.radius.update();
}




void Panel::draw_self() noexcept
{
    const auto size = box_size();

    if (size.x <= 0 || size.y <= 0)
        return;

    background.update_effect(absolute_position(), size);
    background.draw_both();
}
