#include <blackboard/ui/keybinding_formatter.hpp>




using bb::ui::KeybindingFormatter;




std::string KeybindingFormatter::format(KeyChord chord)
{
    if (chord.key == KEY_NULL)
        return { };

    const auto key = key_name(chord.key);
    if (chord.any_modifiers)
        return key + " (any modifiers)";
    if (chord.shortcut_modifier)
        return "Ctrl/Super+" + key;

    std::string result;
    if (chord.ctrl)
        result += "Ctrl+";
    if (chord.shift)
        result += "Shift+";
    if (chord.alt)
        result += "Alt+";
    if (chord.super)
        result += "Super+";
    return result + key;
}


std::string KeybindingFormatter::key_name(KeyboardKey key)
{
    if (key >= KEY_APOSTROPHE && key <= KEY_GRAVE)
        return std::string(1, (char)key);
    if (key >= KEY_F1 && key <= KEY_F12)
        return "F" + std::to_string(1 + key - KEY_F1);
    if (key >= KEY_KP_0 && key <= KEY_KP_9)
        return "Num " + std::to_string(key - KEY_KP_0);

    switch (key)
    {
        case KEY_SPACE: return "Space";
        case KEY_ESCAPE: return "Esc";
        case KEY_ENTER: return "Enter";
        case KEY_TAB: return "Tab";
        case KEY_BACKSPACE: return "Backspace";
        case KEY_INSERT: return "Insert";
        case KEY_DELETE: return "Delete";
        case KEY_RIGHT: return "Right";
        case KEY_LEFT: return "Left";
        case KEY_DOWN: return "Down";
        case KEY_UP: return "Up";
        case KEY_PAGE_UP: return "Page Up";
        case KEY_PAGE_DOWN: return "Page Down";
        case KEY_HOME: return "Home";
        case KEY_END: return "End";
        case KEY_CAPS_LOCK: return "Caps Lock";
        case KEY_SCROLL_LOCK: return "Scroll Lock";
        case KEY_NUM_LOCK: return "Num Lock";
        case KEY_PRINT_SCREEN: return "Print Screen";
        case KEY_PAUSE: return "Pause";
        case KEY_LEFT_SHIFT: return "Left Shift";
        case KEY_LEFT_CONTROL: return "Left Ctrl";
        case KEY_LEFT_ALT: return "Left Alt";
        case KEY_LEFT_SUPER: return "Left Super";
        case KEY_RIGHT_SHIFT: return "Right Shift";
        case KEY_RIGHT_CONTROL: return "Right Ctrl";
        case KEY_RIGHT_ALT: return "Right Alt";
        case KEY_RIGHT_SUPER: return "Right Super";
        case KEY_KB_MENU: return "Keyboard Menu";
        case KEY_KP_DECIMAL: return "Num .";
        case KEY_KP_DIVIDE: return "Num /";
        case KEY_KP_MULTIPLY: return "Num *";
        case KEY_KP_SUBTRACT: return "Num -";
        case KEY_KP_ADD: return "Num +";
        case KEY_KP_ENTER: return "Num Enter";
        case KEY_KP_EQUAL: return "Num =";
        case KEY_BACK: return "Back";
        case KEY_MENU: return "Menu";
        case KEY_VOLUME_UP: return "Volume Up";
        case KEY_VOLUME_DOWN: return "Volume Down";
        default: return "Key " + std::to_string(key);
    }
}
