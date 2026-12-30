#pragma once

#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include <raylib.h>




namespace bb::ui
{




struct KeyChord
{
    KeyboardKey key = KEY_NULL;
    bool ctrl = false;
    bool shift = false;
    bool alt = false;
    bool super = false;
    bool shortcut_modifier = false; // Match Super or Ctrl without Alt, allowing Shift.
    bool any_modifiers = false; // Match regardless of modifier state.


    [[nodiscard]] static KeyChord current(KeyboardKey key) noexcept;
    [[nodiscard]] bool has_shortcut_modifier() const noexcept { return super || (ctrl && !alt); }
    [[nodiscard]] bool matches(KeyChord input) const noexcept; // Match a binding against the current modifier state.
    bool operator==(const KeyChord&) const noexcept = default;
};




class Keybindings
{
public:
    using Action = std::function<void()>;
    using Condition = std::function<bool()>;


private:
    friend class Context;

    struct Binding
    {
        std::string id;
        KeyChord chord;
        std::shared_ptr<Action> action;
        Condition condition;
        bool repeat;
        bool enabled = true;
    };

    std::vector<Binding> bindings_;


public:
    bool enabled = true;
    bool block_parent_scopes = false; // Isolate this subtree from ancestor and global shortcuts.


    // Overlapping chords are rejected. The condition is evaluated before consuming the key and must not mutate bindings.
    bool bind(std::string id, KeyChord chord, Action action, bool repeat = false, Condition condition = {});
    bool rebind(std::string_view id, KeyChord chord) noexcept;
    bool unbind(std::string_view id) noexcept;
    bool set_enabled(std::string_view id, bool enabled) noexcept;
    void clear() noexcept { bindings_.clear(); }

    [[nodiscard]] std::optional<KeyChord> chord_for(std::string_view id) const noexcept;


private:
    [[nodiscard]] static bool overlaps(KeyChord first, KeyChord second) noexcept;
    [[nodiscard]] bool dispatch(KeyChord chord, bool repeated) const;
};




}
