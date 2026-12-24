#pragma once

#include <cstddef>
#include <memory>
#include <vector>

#include <blackboard/app/editor/actions/action.hpp>




namespace bb::editor
{




class ActionHistory
{
private:
    std::vector<std::unique_ptr<Action>> actions_;
    std::size_t position_ = 0;


public:
    void execute(std::unique_ptr<Action> action);
    void undo();
    void redo();
    void clear() noexcept;
};




}
