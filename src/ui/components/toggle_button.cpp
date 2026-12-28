#include <blackboard/ui/components/toggle_button.hpp>




using bb::ui::ToggleButton;




ToggleButton::ToggleButton(const ToggleButtonStateStyle& style) noexcept :
    ToggleButton({ }, { }, style)
{
    layout.emplace();
}


ToggleButton::ToggleButton(const Vector2& position, const Vector2& size, const ToggleButtonStateStyle& style) noexcept
    : Button(position, size, style.untoggled), toggle_state_style(style)
{}




bool ToggleButton::update_state_style(const StateStyle state) noexcept
{
    current_style = state;
    const auto& style = is_toggled() ? toggle_state_style.toggled : toggle_state_style.untoggled;

    // Missing interaction styles fall back to this palette, not the previous one.
    set_style(state ? (style.*state).value_or(style.normal) : style.normal);

    return true;
}


void ToggleButton::on_click(const MouseButtonEvent& button) noexcept
{
    Button::on_click(button);
    toggle();
}
