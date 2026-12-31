#include <blackboard/app/editor/editor_selection_environment.hpp>

#include <blackboard/app/editor/editor.hpp>




using bb::editor::EditorSelectionEnvironment;




EditorSelectionEnvironment::EditorSelectionEnvironment(Editor& editor) noexcept : EditorEnvironment(editor),
    renderer_rl_(nullptr, &selection_mesh_outline_renderer_),

    selection(*this)
{
    selection_effect.background_color = ColorAlpha(RED, 0.65);


    tools_.push_back(&selection);

    set_current_tool(selection);


    left_button.min_drag_distance = 5;
}




void EditorSelectionEnvironment::update() noexcept
{
    EditorEnvironment::update();

    selection_effect.update();
}




void EditorSelectionEnvironment::draw() noexcept
{
    draw_selected_strokes();
    EditorEnvironment::draw();
}


void EditorSelectionEnvironment::draw_selected_strokes() noexcept
{
    if (editor.document().strokes().empty())
        return;

    constexpr float SelectionOutlineBaseThickness = 4;

    selection_mesh_outline_renderer_.overwrite_outline_thickness = SelectionOutlineBaseThickness / editor.canvas().raylib_camera().zoom;

    selection_effect.enable();
    for (const auto* mesh : in_selection_strokes_)
        if (mesh->geometry == StrokeGeometry::Legacy)
            renderer_rl_.draw_stroke_mesh(*mesh);
    for (const auto* mesh : selected_strokes)
        if (mesh->geometry == StrokeGeometry::Legacy)
            renderer_rl_.draw_stroke_mesh(*mesh);
    selection_effect.disable();
}




void EditorSelectionEnvironment::on_enabled() noexcept
{
    EditorEnvironment::on_enabled();

    editor.dynamic_background_color = false;
}


void EditorSelectionEnvironment::on_disabled() noexcept
{
    EditorEnvironment::on_disabled();

    selected_strokes.clear();
    in_selection_strokes_.clear();
}


void EditorSelectionEnvironment::forget_stroke(const StrokeMesh& mesh) noexcept
{
    std::erase(selected_strokes, &mesh);
    std::erase(in_selection_strokes_, &mesh);
}


bool EditorSelectionEnvironment::highlights(const StrokeMesh& mesh) const noexcept
{
    return std::ranges::contains(selected_strokes, &mesh) || std::ranges::contains(in_selection_strokes_, &mesh);
}




void EditorSelectionEnvironment::on_left_button_click() noexcept
{
    editor.set_current_environment(editor.draw_environment);
}


void EditorSelectionEnvironment::on_left_button_drag_start() noexcept
{
    selected_strokes.clear();
    current_tool()->enable();
}


void EditorSelectionEnvironment::on_left_button_drag_end() noexcept
{
    current_tool()->disable();
    add_in_selection_strokes_to_selection();
}


void EditorSelectionEnvironment::add_in_selection_strokes_to_selection() noexcept
{
    for (const auto& in_selection_stroke : in_selection_strokes_)
        if (!std::ranges::contains(selected_strokes, in_selection_stroke))
            selected_strokes.push_back(in_selection_stroke);

    in_selection_strokes_.clear();
}




void EditorSelectionEnvironment::on_right_button_release() noexcept
{
    on_left_button_drag_end();
}


void EditorSelectionEnvironment::on_right_button_drag_start() noexcept
{
    current_tool()->enable();
}


void EditorSelectionEnvironment::on_right_button_drag_end() noexcept
{
    on_left_button_drag_end();
}
