#include <blackboard/app/editor/actions/remove_strokes.hpp>

#include <algorithm>
#include <utility>

#include <blackboard/app/editor/editor.hpp>




using bb::editor::RemoveStrokes;




RemoveStrokes::RemoveStrokes(Editor& editor, std::vector<StrokeId> ids) :
    Action(editor),
    ids_(std::move(ids))
{
    std::ranges::sort(ids_);
    ids_.erase(std::ranges::unique(ids_).begin(), ids_.end());
}




bool RemoveStrokes::execute()
{
    removed_ = editor_.document_.extract_strokes(ids_);
    for (const auto& entry : removed_)
        editor_.discard_stroke_mesh(entry.id);

    return !removed_.empty();
}


void RemoveStrokes::revert()
{
    editor_.document_.restore_strokes(std::move(removed_));
    for (const StrokeId id : ids_)
        if (const auto* entry = editor_.document_.find_stroke(id))
            editor_.cache_stroke_mesh(*entry);
}
