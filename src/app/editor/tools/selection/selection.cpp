#include <blackboard/app/editor/tools/selection/selection.hpp>

#include <blackboard/math/collisions.hpp>
#include <blackboard/app/editor/editor.hpp>




using
bb::math::Rect,
bb::math::Collisions,
bb::editor::Selection;




Selection::Selection(EditorEnvironment& environment) noexcept : Tool(environment),
    selection_environment(dynamic_cast<EditorSelectionEnvironment&>(environment)),
    body(*this)
{}




void Selection::update() noexcept
{
    Tool::update();

    end_position_ = position();
    body.update();
}


void Selection::update_when_active() noexcept
{
    update_selection();
}


void Selection::update_selection() noexcept
{
    selection_environment.in_selection_strokes_.clear();

    for (const auto& entry : editor().document().strokes())
    {
        if (entry.stroke.points.empty())
            continue;

        auto& mesh = editor().stroke_mesh(entry.id);
        if (can_add_stroke_to_selection_list(mesh))
            selection_environment.in_selection_strokes_.push_back(&mesh);
    }
}


size_t Selection::selected_mesh_nodes_for_stroke(const StrokeMesh& mesh) noexcept
{
    const Rectangle area = selection_area();
    return std::ranges::count_if(mesh, [&](const auto& mesh_node) {
        if (mesh.geometry == StrokeGeometry::Swept)
            return CheckCollisionCircleRec(mesh_node.position(), mesh_node.half_thickness(), area);

        return Collisions::point_inside_rectangle(mesh_node.position(), area);
    });
}


bool Selection::can_add_stroke_to_selection_list(const StrokeMesh& mesh) noexcept
{
    const auto selected_nodes = (float)selected_mesh_nodes_for_stroke(mesh);

    if (mesh.size() == 1 && selected_nodes > 0)
        return true;

    return selected_nodes / (float)mesh.size() >= required_selection_ratio &&
        !std::ranges::contains(selection_environment.in_selection_strokes_, &mesh);
}




void Selection::draw() noexcept
{
    body.draw();
}




Vector2 Selection::position() const noexcept
{
    const auto& canvas = editor().canvas();
    return canvas.map_point_using_interpolated_camera(canvas.screen_mouse_position());
}




void Selection::on_enabled() noexcept
{
    start_position_ = position();
}
