#pragma once

#include <functional>
#include <span>
#include <string>
#include <vector>

#include <blackboard/ui/keybindings.hpp>




namespace bb
{




namespace editor
{
class Editor;
}


enum class ActionTrigger
{
    CommandPalette,
    Keybinding
};


struct Action
{
    std::string name;
    std::string type;
    std::string origin;
    std::function<void(ActionTrigger)> execute;
    std::vector<ui::KeyChord> keybindings;
    bool closes_command_palette = true;
};


class Actions
{
private:
    std::vector<Action> actions_;


public:
    explicit Actions(editor::Editor& editor);


    [[nodiscard]] std::span<const Action> all() const noexcept { return actions_; }
    [[nodiscard]] bool dispatch_keybinding(ui::KeyChord chord, bool repeated) const;
};




}
