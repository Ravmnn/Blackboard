#include <blackboard/editor/document.hpp>

#include <algorithm>
#include <iterator>
#include <utility>




using
bb::editor::Document,
bb::editor::DocumentStroke,
bb::editor::StrokeId;




const DocumentStroke* Document::find_stroke(const StrokeId id) const noexcept
{
    const auto entry = std::ranges::lower_bound(strokes_, id, {}, &DocumentStroke::id);
    return entry != strokes_.end() && entry->id == id ? &*entry : nullptr;
}


const DocumentStroke& Document::add_stroke(const Stroke& stroke)
{
    Edit edit{ { next_stroke_id_ }, {} };
    reserve_history_entry();

    strokes_.push_back({ next_stroke_id_, stroke });
    ++next_stroke_id_;

    record_edit(std::move(edit));
    return strokes_.back();
}


void Document::remove_stroke(const StrokeId id) noexcept
{
    remove_strokes({ &id, 1 });
}


void Document::remove_strokes(const std::span<const StrokeId> ids)
{
    Edit edit;

    for (const StrokeId id : ids)
        if (find_stroke(id))
            edit.ids.push_back(id);

    if (edit.ids.empty())
        return;

    std::ranges::sort(edit.ids);
    edit.ids.erase(std::ranges::unique(edit.ids).begin(), edit.ids.end());
    reserve_history_entry();
    toggle_edit(edit);
    record_edit(std::move(edit));
}




std::span<const StrokeId> Document::undo()
{
    if (history_position_ == 0)
        return {};

    auto& edit = history_[history_position_ - 1];
    toggle_edit(edit);
    --history_position_;
    return edit.ids;
}


std::span<const StrokeId> Document::redo()
{
    if (history_position_ == history_.size())
        return {};

    auto& edit = history_[history_position_];
    toggle_edit(edit);
    ++history_position_;
    return edit.ids;
}


void Document::reserve_history_entry()
{
    // Reserve before changing strokes so committing an edit cannot allocate.
    if (history_position_ == history_.capacity())
        history_.reserve(history_.capacity() * 2 + 1);
}


void Document::record_edit(Edit edit) noexcept
{
    history_.erase(history_.begin() + (long)history_position_, history_.end());
    history_.push_back(std::move(edit));
    ++history_position_;
}


void Document::toggle_edit(Edit& edit)
{
    if (edit.removed.empty())
    {
        edit.removed.reserve(edit.ids.size());
        const auto first_removed = std::stable_partition(strokes_.begin(), strokes_.end(), [&](const DocumentStroke& entry) {
            return !std::ranges::binary_search(edit.ids, entry.id);
        });
        edit.removed.insert(edit.removed.end(), std::make_move_iterator(first_removed), std::make_move_iterator(strokes_.end()));
        strokes_.erase(first_removed, strokes_.end());
        return;
    }

    const auto previous_size = strokes_.size();
    strokes_.insert(strokes_.end(), std::make_move_iterator(edit.removed.begin()), std::make_move_iterator(edit.removed.end()));
    // IDs are assigned in drawing order, including after an edit branches the history.
    std::ranges::inplace_merge(strokes_, strokes_.begin() + previous_size, {}, &DocumentStroke::id);
    edit.removed.clear();
}
