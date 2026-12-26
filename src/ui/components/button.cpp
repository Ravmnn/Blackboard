#include <blackboard/ui/components/button.hpp>

#include <blackboard/math/collisions.hpp>
#include <blackboard/ui/context.hpp>




using bb::ui::Button;




Button::Button(const Vector2& position, const Vector2& size, const ButtonStateStyle& style) noexcept :
    RoundedRectangle(position, size, style.normal),
    Clickable(MousePositionProvider::screen()),
    state_style(style)
{
    add_mouse_button_event(MainButtonId, mouse_position_provider, this);

    main_button().down.subscribe([this](const auto& button) { on_down(button); }, "button.down_callback");
    main_button().press.subscribe([this](const auto& button) { on_press(button); }, "button.press_callback");
    main_button().release.subscribe([this](const auto& button) { on_release(button); }, "button.release_callback");
    main_button().click.subscribe([this](const auto& button) { on_click(button); }, "button.click_callback");
    main_button().drag_start.subscribe([this](const auto& button) { on_drag_start(button); }, "button.drag_start_callback");
    main_button().drag_end.subscribe([this](const auto& button) { on_drag_end(button); }, "button.drag_end_callback");
}




bool Button::is_point_over(const Vector2& point) const noexcept
{
    return math::Collisions::point_inside_rounded_rectangle(point, absolute_bounding_box(), corner_radius());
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
        update_state_style(nullptr);
}


void Button::update_inactive() noexcept
{
    update_state_style(&ButtonStateStyle::disabled);
    if (!state_style.disabled)
        return;

    update_geometry();
}


void Button::update_state_style(const StateStyle state) noexcept
{
    if (state == current_style)
        return;

    current_style = state;
    const auto* style = &state_style.normal;
    if (state)
    {
        const auto& optional_style = state_style.*state;
        if (!optional_style)
            return;
        style = &*optional_style;
    }

    radius = style->radius;
    color = style->color;
    outline_thickness = style->outline_thickness;
    outline_color = style->outline_color;
}




void Button::on_press(const MouseButtonEvent& /* unused */) noexcept
{
    if (context)
        context->set_focus_to(this);
}
