#include <blackboard/app/editor/tools/brush/brush.hpp>

#include <algorithm>

#include <blackboard/app/editor/editor.hpp>




using bb::editor::Brush;




Brush::Brush(EditorEnvironment& environment, const float thickness) noexcept : Tool(environment),
    color_(environment.editor.palette.current_color()),
    thickness(thickness),
    body(*this)
{}




void Brush::update() noexcept
{
    color_ = editor().palette.current_color();
    Tool::update();
    body.update();
}


void Brush::update_when_active() noexcept
{
    if (got_active.triggered())
        return;

    sample_pointer();
}


void Brush::sample_pointer() noexcept
{
    const auto& canvas = editor().canvas();
    const Vector2 screen = canvas.screen_mouse_position();
    const double time = GetTime();
    const Vector2 stabilized = stabilizer_.sample(screen, time);
    input_.sample(screen, canvas.map_point_using_interpolated_camera(stabilized), time, color_);
}


void Brush::finish_stroke() noexcept
{
    editor().add_stroke(stroke());
    clear_stroke();
}


float Brush::current_thickness() const noexcept
{
    return stroke().points.empty() ? thickness : stroke().points.back().thickness;
}


float Brush::thickness_variation() const noexcept
{
    return stroke().points.empty() ? std::clamp(stroke_settings.pressure_width_variation, 0.0f, 1.0f) : input_.width_variation();
}




void Brush::on_got_active() noexcept
{
    const auto& canvas = editor().canvas();
    const Vector2 screen = canvas.screen_mouse_position();
    const double time = GetTime();
    stabilizer_.begin(screen, time, stroke_settings.stabilization);
    input_.begin(screen, canvas.map_point_using_interpolated_camera(screen), time, thickness, color_, stroke_settings);
}


void Brush::on_got_inactive() noexcept
{
    if (environment.left_button.release.triggered())
        sample_pointer();

    finish_stroke();
}


void Brush::on_changed_out() noexcept
{
    if (active())
        disable();

    was_active_ = false;
    on_got_inactive();
}




void Brush::draw() noexcept
{
    body.draw();
}




Vector2 Brush::position() const noexcept
{
    if (active() && stabilizer_.enabled() && !stroke().points.empty())
        return stroke().points.back().position;

    const auto& canvas = editor().canvas();
    return canvas.map_point_using_interpolated_camera(canvas.screen_mouse_position());
}
