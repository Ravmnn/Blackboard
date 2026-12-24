#include <blackboard/app/editor/actions/remove_stroke.hpp>

#include <utility>

#include <blackboard/app/editor/editor.hpp>




using bb::editor::RemoveStroke;




RemoveStroke::RemoveStroke(Editor& editor, StrokeId id) :
    Action(editor),
    id_(id)
{}




bool RemoveStroke::execute()
{
    removed_ = editor_.document_.extract_stroke(id_);
    if (!removed_)
        return false;

    editor_.discard_stroke_mesh(id_);
    return true;
}


void RemoveStroke::revert()
{
    editor_.cache_stroke_mesh(editor_.document_.restore_stroke(std::move(*removed_)));
    removed_.reset();
}
