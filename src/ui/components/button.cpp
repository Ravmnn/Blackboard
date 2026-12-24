#include <blackboard/ui/components/button.hpp>

#include <blackboard/ui/context.hpp>




using bb::ui::Button;




Button::Button(const Vector2& position, const Vector2& size, const float radius, const Color& color,
    const float outline_thickness, const Color& outline_color) noexcept :

    RoundedRectangle(position, size, radius, color, outline_thickness, outline_color),
    Clickable(MousePositionProvider::screen())
{
    add_mouse_button_event(MainButtonId, mouse_position_provider, this);

    main_button().down.subscribe([this](const auto& button) { on_down(button); });
    main_button().press.subscribe([this](const auto& button) { on_press(button); });
    main_button().release.subscribe([this](const auto& button) { on_release(button); });
    main_button().click.subscribe([this](const auto& button) { on_click(button); });
    main_button().drag_start.subscribe([this](const auto& button) { on_drag_start(button); });
    main_button().drag_end.subscribe([this](const auto& button) { on_drag_end(button); });
}




bool Button::is_point_over(const Vector2& point) const noexcept
{
    const auto box = absolute_bounding_box();
    if (box.width <= 0 || box.height <= 0)
        return false;

    const float corner = corner_radius();
    const Vector2 inner = {
        std::clamp(point.x, box.x + corner, box.x + box.width - corner),
        std::clamp(point.y, box.y + corner, box.y + box.height - corner)
    };

    const float dx = point.x - inner.x;
    const float dy = point.y - inner.y;

    return dx * dx + dy * dy <= corner * corner;
}




void Button::update_self() noexcept
{
    RoundedRectangle::update_self();
    Clickable::update();
}




void Button::on_press(const MouseButtonEvent& /* unused */) noexcept
{
    if (ui_context)
        ui_context->set_focus_to(this);
}
