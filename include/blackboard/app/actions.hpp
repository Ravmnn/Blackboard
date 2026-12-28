#pragma once

#include <functional>
#include <span>
#include <string>
#include <vector>




namespace bb
{




namespace editor
{
class Editor;
}


struct Action
{
    std::string name;
    std::string type;
    std::string origin;
    std::function<void()> execute;
};


class Actions
{
private:
    [[maybe_unused]] editor::Editor& editor_;
    std::vector<Action> actions_;


public:
    explicit Actions(editor::Editor& editor);


    [[nodiscard]] std::span<const Action> all() const noexcept { return actions_; }
};




}
