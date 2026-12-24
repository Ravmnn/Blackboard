#include <blackboard/app/editor/actions/new_stroke.hpp>

#include <utility>

#include <blackboard/app/editor/editor.hpp>




using bb::editor::NewStroke;




NewStroke::NewStroke(Editor& editor, const Stroke& stroke) :
    Action(editor),
    entry_{ 0, stroke }
{}




bool NewStroke::execute()
{
    if (entry_.stroke.points.empty())
        return false;

    const auto& added = entry_.id == 0
        ? editor_.document_.add_stroke(std::move(entry_.stroke))
        : editor_.document_.restore_stroke(std::move(entry_));
    entry_.id = added.id;
    editor_.cache_stroke_mesh(added);
    return true;
}


void NewStroke::revert()
{
    entry_ = editor_.document_.extract_stroke(entry_.id).value();
    editor_.discard_stroke_mesh(entry_.id);
}
