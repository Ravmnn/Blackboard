#pragma once

#include <blackboard/app/editor/actions/action.hpp>
#include <blackboard/app/editor/document.hpp>




namespace bb::editor
{




class StrokeSetColor final : public Action
{
private:
    StrokeId id_;
    Color color_;
    std::vector<Color> previous_colors_;


public:
    StrokeSetColor(Editor& editor, StrokeId id, Color color);


    bool execute() override;
    void revert() override;
};




}
