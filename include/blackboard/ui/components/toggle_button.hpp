#pragma once

#include <blackboard/ui/components/button.hpp>
#include <blackboard/ui/toggleable.hpp>




namespace bb::ui
{




class ToggleButton : public Button, public Toggleable
{
public:
    using Button::Button;
    using Toggleable::toggle; // Keep toggle state separate from Focusable::toggle().


protected:
    void on_click(const MouseButtonEvent& button) noexcept override;
};




}
