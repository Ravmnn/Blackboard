#pragma once

#include <blackboard/app/editor/actions/action.hpp>
#include <blackboard/app/editor/document.hpp>




namespace bb::editor
{




class RemoveStrokes final : public Action
{
private:
    std::vector<StrokeId> ids_;
    std::vector<DocumentStroke> removed_;


public:
    RemoveStrokes(Editor& editor, std::vector<StrokeId> ids);


    bool execute() override;
    void revert() override;
};




}
