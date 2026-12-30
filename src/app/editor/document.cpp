#include <blackboard/app/editor/document.hpp>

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


DocumentStroke* Document::find_stroke(const StrokeId id) noexcept
{
    return const_cast<DocumentStroke*>(std::as_const(*this).find_stroke(id));
}




const DocumentStroke& Document::add_stroke(Stroke stroke)
{
    strokes_.push_back({ next_stroke_id_, std::move(stroke) });
    ++next_stroke_id_;
    return strokes_.back();
}


std::optional<DocumentStroke> Document::extract_stroke(const StrokeId id)
{
    const auto entry = std::ranges::lower_bound(strokes_, id, {}, &DocumentStroke::id);
    if (entry == strokes_.end() || entry->id != id)
        return std::nullopt;

    auto removed = std::move(*entry);
    strokes_.erase(entry);
    return removed;
}


const DocumentStroke& Document::restore_stroke(DocumentStroke entry)
{
    const auto position = std::ranges::lower_bound(strokes_, entry.id, {}, &DocumentStroke::id);
    return *strokes_.insert(position, std::move(entry));
}




std::vector<DocumentStroke> Document::extract_strokes(const std::span<const StrokeId> ids)
{
    std::vector<DocumentStroke> removed;
    removed.reserve(ids.size());

    const auto first_removed = std::stable_partition(strokes_.begin(), strokes_.end(), [&](const DocumentStroke& entry) {
        return !std::ranges::binary_search(ids, entry.id);
    });

    removed.insert(removed.end(), std::make_move_iterator(first_removed), std::make_move_iterator(strokes_.end()));
    strokes_.erase(first_removed, strokes_.end());
    return removed;
}


void Document::restore_strokes(std::vector<DocumentStroke> entries)
{
    const auto previous_size = strokes_.size();
    strokes_.insert(strokes_.end(), std::make_move_iterator(entries.begin()), std::make_move_iterator(entries.end()));

    // IDs preserve drawing order even after branching the history.
    std::ranges::inplace_merge(strokes_, strokes_.begin() + (long)previous_size, {}, &DocumentStroke::id);
}




std::vector<DocumentStroke> Document::extract_all_strokes() noexcept
{
    return std::exchange(strokes_, { });
}
