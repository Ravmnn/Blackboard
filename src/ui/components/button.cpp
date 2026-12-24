#include <blackboard/ui/components/button.hpp>

#include <blackboard/ui/context.hpp>




using bb::ui::Button;




Button::Button(const Context& context, const Vector2& position, const Vector2& size) noexcept
    : Button(context.style.button, position, size)
{
}


Button::Button(const ButtonStateStyle& style, const Vector2& position, const Vector2& size) noexcept
    : Button(position, size)
{
    state_style_ = style;

    if (const auto& normal = state_style_.normal)
    {
        radius.set_value_immediately(normal->radius);
        color.set_value_immediately(normal->color);
        outline_thickness.set_value_immediately(normal->outline_thickness);
        outline_color.set_value_immediately(normal->outline_color);
    }
}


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




void Button::update() noexcept
{
    if (!accepts_interaction())
    {
        if (visible)
            update_inactive();
        return;
    }

    RoundedRectangle::update();
}


void Button::update_self() noexcept
{
    Clickable::update();

    if (!accepts_interaction() || !can_receive_input())
        update_state_style(&ButtonStateStyle::disabled);
    else if (captures_button(MainButtonId) && main_button().is_button_down())
        update_state_style(&ButtonStateStyle::pressed);
    else if (is_hover())
        update_state_style(&ButtonStateStyle::hovered);
    else if (is_focused())
        update_state_style(&ButtonStateStyle::focused);
    else
        update_state_style(&ButtonStateStyle::normal);

    RoundedRectangle::update_self();
}


void Button::update_inactive() noexcept
{
    update_state_style(&ButtonStateStyle::disabled);
    if (!state_style_.disabled)
        return;

    radius.update();
    RoundedRectangle::update_self();
}


void Button::update_state_style(const StateStyle state) noexcept
{
    if (state == current_style_)
        return;

    current_style_ = state;
    if (const auto& style = state_style_.*state)
    {
        radius = style->radius;
        color = style->color;
        outline_thickness = style->outline_thickness;
        outline_color = style->outline_color;
    }
}




void Button::on_press(const MouseButtonEvent& /* unused */) noexcept
{
    if (ui_context)
        ui_context->set_focus_to(this);
}
