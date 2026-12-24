#include <blackboard/ui/clickable.hpp>




using bb::ui::Clickable;




Clickable::Clickable(const MousePositionProvider& mouse_position_provider) noexcept
    : mouse_position_provider(mouse_position_provider)
{
    entered.subscribe([this]() { on_entered(); }, "bb::Clickable::entered_callback");
    leaved.subscribe([this]() { on_leaved(); }, "bb::Clickable::leaved_callback");
    hover.subscribe([this]() { on_hover(); }, "bb::Clickable::hover_callback");
}




bool Clickable::captures_button(int button) const noexcept
{
    return button >= 0 && (size_t)button < captured_buttons_.size() && captured_buttons_[button];
}


void Clickable::route_buttons(bool eligible) noexcept
{
    if (!eligible)
    {
        if (captured_buttons_.any())
        {
            on_pointer_cancelled();
            captured_buttons_.reset();
            reset_buttons_state();
        }

        update_interaction();
        return;
    }

    for (size_t button = 0; button < captured_buttons_.size(); ++button)
    {
        if (IsMouseButtonPressed((int)button))
            captured_buttons_.set(button, caught_mouse_input);
        else if (!IsMouseButtonDown((int)button) && !IsMouseButtonReleased((int)button))
            captured_buttons_.reset(button);
    }
}




void Clickable::finish_pointer_frame() noexcept
{
    for (size_t button = 0; button < captured_buttons_.size(); ++button)
        if (IsMouseButtonReleased((int)button))
            captured_buttons_.reset(button);
}




void Clickable::update() noexcept
{
    update_interaction();

    MouseButtonSet::update();
}


void Clickable::update_interaction() noexcept
{
    was_hover_ = hover_;
    hover_ = caught_mouse_input;

    if (was_hover_ && !hover_)
        leaved.trigger();

    if (!was_hover_ && hover_)
        entered.trigger();

    if (hover_)
        hover.trigger();
}