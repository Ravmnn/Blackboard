#pragma once

#include <blackboard/editor/actions/action.hpp>
#include <blackboard/editor/document.hpp>




namespace bb::editor
{




class RemoveStroke final : public Action
{
private:
    StrokeId id_;
    std::optional<DocumentStroke> removed_;


public:
    RemoveStroke(Editor& editor, StrokeId id);


    bool execute() override;
    void revert() override;
};




}
