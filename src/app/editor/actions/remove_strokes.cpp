#include <blackboard/app/editor/actions/remove_strokes.hpp>

#include <algorithm>
#include <utility>

#include <blackboard/app/editor/editor.hpp>




using bb::editor::RemoveStrokes;




RemoveStrokes::RemoveStrokes(Editor& editor, std::vector<StrokeId> stroke_ids) :
    Action(editor),
    ids_(std::move(stroke_ids))
{
    auto& ids = *ids_;
    std::ranges::sort(ids);
    ids.erase(std::ranges::unique(ids).begin(), ids.end());
}




bool RemoveStrokes::execute()
{
    removed_ = ids_ ? editor_.document_.extract_strokes(*ids_) : editor_.document_.extract_all_strokes();
    for (const auto& entry : removed_)
        editor_.discard_stroke_mesh(entry.id);

    return !removed_.empty();
}


void RemoveStrokes::revert()
{
    editor_.document_.restore_strokes(std::move(removed_));

    if (!ids_)
    {
        for (const auto& entry : editor_.document_.strokes())
            editor_.cache_stroke_mesh(entry);
        return;
    }

    for (const StrokeId id : *ids_)
        if (const auto* entry = editor_.document_.find_stroke(id))
            editor_.cache_stroke_mesh(*entry);
}
