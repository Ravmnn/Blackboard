#pragma once

#include <blackboard/ui/components/button.hpp>
#include <blackboard/ui/toggleable.hpp>




namespace bb::ui
{




class ToggleButton : public Button, public Toggleable
{
public:
    ToggleButtonStateStyle toggle_state_style{ .toggled = state_style, .untoggled = state_style };


    using Button::Button;
    using Toggleable::toggle; // Keep toggle state separate from Focusable::toggle().


    explicit ToggleButton(const ToggleButtonStateStyle& style) noexcept;
    ToggleButton(const Vector2& position, const Vector2& size, const ToggleButtonStateStyle& style) noexcept;


protected:
    bool update_state_style(StateStyle state) noexcept override;
    void on_click(const MouseButtonEvent& button) noexcept override;
};




}
