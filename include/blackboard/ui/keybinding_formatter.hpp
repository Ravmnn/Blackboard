#pragma once

#include <string>

#include <blackboard/ui/keybindings.hpp>




namespace bb::ui
{




class KeybindingFormatter
{
public:
    [[nodiscard]] static std::string format(KeyChord chord);


private:
    [[nodiscard]] static std::string key_name(KeyboardKey key);
};




}
