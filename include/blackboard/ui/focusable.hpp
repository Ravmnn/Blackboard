#pragma once

#include <raylib.h>

#include <blackboard/event.hpp>




namespace bb::ui
{




class Focusable
{
private:
    friend class Context;

    bool key_consumed_ = false;

    void reset_keyboard_events() noexcept;
    void route_key(KeyboardKey key, bool pressed, bool repeated, bool down, bool released) noexcept;


protected:
    bool is_focused_ = false;


public:
    Event<> focused;
    Event<> unfocused;

    Event<KeyboardKey> key_pressed;
    Event<KeyboardKey> key_repeated;
    Event<KeyboardKey> key_down;
    Event<KeyboardKey> key_released;


    Focusable() noexcept;


    [[nodiscard]] bool is_focused() const noexcept { return is_focused_; }

    void focus() noexcept;
    void unfocus() noexcept;
    void toggle() noexcept;

    void consume_key() noexcept { key_consumed_ = true; } // Suppress bindings for the current key event.


    [[nodiscard]] bool has_keyboard_focus() const noexcept;
    [[nodiscard]] bool is_key_pressed(KeyboardKey key, bool include_repeat = false) const noexcept;
    [[nodiscard]] bool is_key_repeated(KeyboardKey key) const noexcept;
    [[nodiscard]] bool is_key_down(KeyboardKey key) const noexcept;
    [[nodiscard]] bool is_key_released(KeyboardKey key) const noexcept;

    [[nodiscard]] bool is_ctrl_down() const noexcept;
    [[nodiscard]] bool is_shift_down() const noexcept;
    [[nodiscard]] bool is_alt_down() const noexcept;
    [[nodiscard]] bool is_super_down() const noexcept;
    [[nodiscard]] bool is_shortcut_down() const noexcept;


protected:
    virtual void on_focus() noexcept {}
    virtual void on_unfocus() noexcept {}

    virtual void on_key_pressed(KeyboardKey) noexcept {}
    virtual void on_key_repeated(KeyboardKey) noexcept {}
    virtual void on_key_down(KeyboardKey) noexcept {}
    virtual void on_key_released(KeyboardKey) noexcept {}
};




}
