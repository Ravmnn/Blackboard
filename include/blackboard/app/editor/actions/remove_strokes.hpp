#pragma once

#include <optional>
#include <vector>

#include <blackboard/app/editor/actions/action.hpp>
#include <blackboard/app/editor/document.hpp>




namespace bb::editor
{




class RemoveStrokes : public Action
{
private:
    std::optional<std::vector<StrokeId>> ids_; // No list means all strokes present at execution time.
    std::vector<DocumentStroke> removed_;


protected:
    explicit RemoveStrokes(Editor& editor) noexcept : Action(editor) {}


public:
    RemoveStrokes(Editor& editor, std::vector<StrokeId> ids);


    bool execute() override;
    void revert() override;
};




}
