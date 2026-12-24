#include <blackboard/app/editor/actions/stroke_set_color.hpp>

#include <algorithm>

#include <blackboard/app/editor/editor.hpp>




using bb::editor::StrokeSetColor;




StrokeSetColor::StrokeSetColor(Editor& editor, StrokeId id, Color color) :
    Action(editor),
    id_(id),
    color_(color)
{}




bool StrokeSetColor::execute()
{
    auto* entry = editor_.document_.find_stroke(id_);
    if (!entry)
        return false;

    auto& stroke = entry->stroke;
    if (std::ranges::all_of(stroke.points, [&](const StrokePoint& point) { return ColorIsEqual(point.color, color_); }))
        return false;

    previous_colors_.clear();
    previous_colors_.reserve(stroke.points.size());
    for (const auto& point : stroke.points)
        previous_colors_.push_back(point.color);

    stroke.set_color(color_);
    editor_.discard_stroke_mesh(id_);
    editor_.cache_stroke_mesh(*entry);
    return true;
}


void StrokeSetColor::revert()
{
    auto& entry = *editor_.document_.find_stroke(id_);
    for (std::size_t i = 0; i < previous_colors_.size(); ++i)
        entry.stroke.points[i].color = previous_colors_[i];

    editor_.discard_stroke_mesh(id_);
    editor_.cache_stroke_mesh(entry);
}
