#include <blackboard/app/debug/statistics_imgui.hpp>

#include <format>

#include <blackboard/debug/imgui_widget.hpp>
#include <blackboard/app/editor/editor.hpp>




using bb::debug::StatisticsImGui;




void StatisticsImGui::draw(const editor::Editor& editor) noexcept
{
    if (!is_open)
        return;

    ImGuiWidget::begin_window("Statistics", { 380, 340 }, is_open);

    ImGuiWidget::separator("Document");
    ImGuiWidget::text_value("Strokes", editor.document().strokes().size());
    ImGuiWidget::text_value("Mesh triangles", editor.document_triangle_count());
    ImGuiWidget::text_value("Preview triangles", editor.preview_triangle_count());

    ImGuiWidget::separator("Brush");
    const auto& brush = editor.draw_environment.brush;
    const Vector2 speed = brush.drawing_speed();
    ImGuiWidget::text_value("Screen speed", std::format("{:.1f} px/s", speed.x));
    ImGuiWidget::text_value("Canvas speed", std::format("{:.1f} units/s", speed.y));
    ImGuiWidget::text_value("Stroke distance (screen)", std::format("{:.1f} px", brush.stroke_screen_distance()));
    ImGuiWidget::text_value("Stroke distance (canvas)", std::format("{:.1f} units", brush.stroke_canvas_distance()));
    ImGuiWidget::text_value("Base thickness", std::format("{:.2f}", brush.nominal_thickness()));
    ImGuiWidget::text_value("Thickness variation", std::format("±{:.1f}%", brush.thickness_variation() * 100));
    ImGuiWidget::text_value("Current thickness", std::format("{:.2f}", brush.current_thickness()));


    ImGuiWidget::end_window();
}
