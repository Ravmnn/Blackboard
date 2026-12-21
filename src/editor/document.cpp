#include <blackboard/editor/document.hpp>




using
bb::editor::Document,
bb::editor::DocumentStroke;




const DocumentStroke& Document::add_stroke(const Stroke& stroke)
{
    strokes_.push_back({ next_stroke_id_, stroke });
    ++next_stroke_id_;
    return strokes_.back();
}


void Document::remove_stroke(const StrokeId id) noexcept
{
    std::erase_if(strokes_, [id](const DocumentStroke& entry) { return entry.id == id; });
}
