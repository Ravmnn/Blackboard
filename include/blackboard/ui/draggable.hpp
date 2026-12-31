#pragma once

#include <blackboard/mouse_button_event.hpp>




namespace bb::ui
{




class Draggable
{
private:
    Vector2 grab_offset_ = { };


public:
    virtual ~Draggable() = default;


protected:
    // Use the captured button's events so cancellation cannot leave a drag active.
    void update_drag(const MouseButtonEvent& button) noexcept
    {
        const auto pointer = button.mouse_position_provider.screen_mouse_position();
        if (button.is_pressed())
            grab_offset_ = pointer - drag_position();

        if (button.is_down() || button.is_released())
            on_drag(pointer - grab_offset_);
    }


    [[nodiscard]] virtual Vector2 drag_position() const noexcept = 0;
    virtual void on_drag(Vector2 position) noexcept = 0;
};




}
