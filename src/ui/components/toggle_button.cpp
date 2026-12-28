#include <blackboard/ui/components/toggle_button.hpp>




using bb::ui::ToggleButton;




void ToggleButton::on_click(const MouseButtonEvent& button) noexcept
{
    Button::on_click(button);
    toggle();
}
