#include <blackboard/ui/focusable.hpp>

#include <blackboard/ui/context.hpp>




using bb::ui::Focusable;




Focusable::Focusable() noexcept
{
    focused.subscribe([this]() noexcept { on_focus(); }, "focusable.focused_callback");
    unfocused.subscribe([this]() noexcept { on_unfocus(); }, "focusable.unfocused_callback");

    key_pressed.subscribe([this](KeyboardKey key) noexcept { on_key_pressed(key); }, "focusable.key_pressed_callback");
    key_repeated.subscribe([this](KeyboardKey key) noexcept { on_key_repeated(key); }, "focusable.key_repeated_callback");
    key_down.subscribe([this](KeyboardKey key) noexcept { on_key_down(key); }, "focusable.key_down_callback");
    key_released.subscribe([this](KeyboardKey key) noexcept { on_key_released(key); }, "focusable.key_released_callback");
}




void Focusable::focus() noexcept
{
    const bool was_focused = is_focused_;
    is_focused_ = true;

    if (!was_focused)
        focused.trigger();
}


void Focusable::unfocus() noexcept
{
    const bool was_focused = is_focused_;
    is_focused_ = false;

    if (was_focused)
    {
        reset_keyboard_events();
        unfocused.trigger();
    }
}


void Focusable::toggle() noexcept
{
    is_focused_ ? unfocus() : focus();
}




bool Focusable::has_keyboard_focus() const noexcept
{
    if (!is_focused_)
        return false;

    const auto* component = dynamic_cast<const Component*>(this);
    return component && component->context && component->context->has_keyboard_focus(*component);
}


bool Focusable::is_key_pressed(KeyboardKey key, bool include_repeat) const noexcept
{
    return has_keyboard_focus() && (IsKeyPressed(key) || (include_repeat && IsKeyPressedRepeat(key)));
}


bool Focusable::is_key_repeated(KeyboardKey key) const noexcept
{
    return has_keyboard_focus() && IsKeyPressedRepeat(key);
}


bool Focusable::is_key_down(KeyboardKey key) const noexcept
{
    return has_keyboard_focus() && IsKeyDown(key);
}


bool Focusable::is_key_released(KeyboardKey key) const noexcept
{
    return has_keyboard_focus() && IsKeyReleased(key);
}




bool Focusable::is_ctrl_down() const noexcept
{
    return is_key_down(KEY_LEFT_CONTROL) || is_key_down(KEY_RIGHT_CONTROL);
}


bool Focusable::is_shift_down() const noexcept
{
    return is_key_down(KEY_LEFT_SHIFT) || is_key_down(KEY_RIGHT_SHIFT);
}


bool Focusable::is_alt_down() const noexcept
{
    return is_key_down(KEY_LEFT_ALT) || is_key_down(KEY_RIGHT_ALT);
}


bool Focusable::is_super_down() const noexcept
{
    return is_key_down(KEY_LEFT_SUPER) || is_key_down(KEY_RIGHT_SUPER);
}


bool Focusable::is_shortcut_down() const noexcept
{
    return has_keyboard_focus() && KeyChord::current(KEY_NULL).has_shortcut_modifier();
}




void Focusable::reset_keyboard_events() noexcept
{
    key_pressed.update();
    key_repeated.update();
    key_down.update();
    key_released.update();
}


void Focusable::route_key(KeyboardKey key, bool pressed, bool repeated, bool down, bool released) noexcept
{
    key_consumed_ = false;
    if (pressed)
        key_pressed.trigger(key);
    if (repeated && has_keyboard_focus())
        key_repeated.trigger(key);
    if (down && has_keyboard_focus())
        key_down.trigger(key);
    if (released && has_keyboard_focus())
        key_released.trigger(key);
}
