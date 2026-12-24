#pragma once

#include <blackboard/app/editor/actions/action.hpp>
#include <blackboard/app/editor/document.hpp>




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
