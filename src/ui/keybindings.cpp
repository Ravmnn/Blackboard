#include <blackboard/ui/keybindings.hpp>

#include <algorithm>
#include <utility>




using
bb::ui::KeyChord,
bb::ui::Keybindings;




KeyChord KeyChord::current(KeyboardKey key) noexcept
{
    // A modifier used as the primary key does not require itself as a modifier.
    const auto held = [key](KeyboardKey left, KeyboardKey right)
    {
        return (key != left && IsKeyDown(left)) || (key != right && IsKeyDown(right));
    };

    return {
        .key = key,
        .ctrl = held(KEY_LEFT_CONTROL, KEY_RIGHT_CONTROL),
        .shift = held(KEY_LEFT_SHIFT, KEY_RIGHT_SHIFT),
        .alt = held(KEY_LEFT_ALT, KEY_RIGHT_ALT),
        .super = held(KEY_LEFT_SUPER, KEY_RIGHT_SUPER)
    };
}


bool KeyChord::matches(KeyChord input) const noexcept
{
    if (key != input.key)
        return false;

    if (any_modifiers)
        return true;
    if (shortcut_modifier)
        return input.has_shortcut_modifier();

    return *this == input;
}




bool Keybindings::overlaps(KeyChord first, KeyChord second) noexcept
{
    if (first.key != second.key)
        return false;

    if (first.any_modifiers || second.any_modifiers)
        return true;

    if (first.shortcut_modifier && second.shortcut_modifier)
        return true;
    if (second.shortcut_modifier)
        return second.matches(first);

    return first.matches(second);
}


bool Keybindings::bind(std::string id, KeyChord chord, Action action, bool repeat, Condition condition)
{
    if (id.empty() || !action || chord.key <= KEY_NULL || chord.key > KEY_KB_MENU)
        return false;

    if (std::ranges::contains(bindings_, id, &Binding::id) ||
        std::ranges::any_of(bindings_, [chord](const Binding& binding) { return overlaps(binding.chord, chord); }))
        return false;

    bindings_.push_back({ std::move(id), chord, std::make_shared<Action>(std::move(action)), std::move(condition), repeat });
    return true;
}


bool Keybindings::rebind(std::string_view id, KeyChord chord) noexcept
{
    auto binding = std::ranges::find(bindings_, id, &Binding::id);
    if (binding == bindings_.end() || chord.key <= KEY_NULL || chord.key > KEY_KB_MENU)
        return false;

    if (std::ranges::any_of(bindings_, [&](const Binding& other) { return &other != &*binding && overlaps(other.chord, chord); }))
        return false;

    binding->chord = chord;
    return true;
}


bool Keybindings::unbind(std::string_view id) noexcept
{
    auto binding = std::ranges::find(bindings_, id, &Binding::id);
    if (binding == bindings_.end())
        return false;

    bindings_.erase(binding);
    return true;
}


bool Keybindings::set_enabled(std::string_view id, bool enabled) noexcept
{
    auto binding = std::ranges::find(bindings_, id, &Binding::id);
    if (binding == bindings_.end())
        return false;

    binding->enabled = enabled;
    return true;
}


std::optional<KeyChord> Keybindings::chord_for(std::string_view id) const noexcept
{
    const auto binding = std::ranges::find(bindings_, id, &Binding::id);
    if (binding == bindings_.end())
        return std::nullopt;

    return binding->chord;
}




bool Keybindings::dispatch(KeyChord chord, bool repeated) const
{
    if (!enabled)
        return false;

    const auto binding = std::ranges::find_if(bindings_, [chord](const Binding& binding)
    {
        return binding.chord.matches(chord);
    });
    if (binding == bindings_.end() || !binding->enabled || (binding->condition && !binding->condition()))
        return false;

    // A press-only action still owns repeats; never repeat a different action in a parent.
    if (!repeated || binding->repeat)
    {
        const auto action = binding->action; // The callback may remove or replace its own binding.
        (*action)();
    }

    return true;
}
