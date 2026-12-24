#pragma once

#include <blackboard/editor/actions/action.hpp>
#include <blackboard/editor/document.hpp>




namespace bb::editor
{




class NewStroke final : public Action
{
private:
    DocumentStroke entry_;


public:
    NewStroke(Editor& editor, const Stroke& stroke);


    bool execute() override;
    void revert() override;
};




}
