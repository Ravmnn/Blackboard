#pragma once

#include <memory>
#include <vector>

#include <blackboard/app/editor/actions/action.hpp>




namespace bb::editor
{




class CompositeAction final : public Action
{
private:
    std::vector<std::unique_ptr<Action>> actions_;
    std::vector<Action*> executed_; // Only children that changed the editor are reverted.


public:
    CompositeAction(Editor& editor, std::vector<std::unique_ptr<Action>> actions);


    bool execute() override;
    void revert() override;
};




}
