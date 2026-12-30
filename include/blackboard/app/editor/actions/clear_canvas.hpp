#pragma once

#include <blackboard/app/editor/actions/remove_strokes.hpp>




namespace bb::editor
{




class ClearCanvas final : public RemoveStrokes
{
public:
    explicit ClearCanvas(Editor& editor) noexcept : RemoveStrokes(editor) {}
};




}
