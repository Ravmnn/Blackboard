#include <blackboard/app/editor/tools/brush/brush.hpp>

#include <blackboard/app/editor/editor.hpp>




using
bb::editor::StrokePoint,
bb::editor::Brush;




Brush::Brush(EditorEnvironment& environment, const float thickness) noexcept : Tool(environment),
    stroke_({}),
    color_(environment.editor.palette.current_color()),
    thickness(thickness),
    cursor(1.01),
    body(*this)
{}




void Brush::update() noexcept
{
    Tool::update();

    color_ = editor().palette.current_color();

    update_cursor();
    body.update();

    current_thickness_ = thickness_from_speed();
}


void Brush::update_when_active() noexcept
{
    if (got_active.triggered())
        return;

    add_stroke_point();
}


void Brush::update_cursor() noexcept
{
    cursor.target_position = editor().canvas().mouse_position();
    cursor.immediate = !active();
    cursor.update();
}


void Brush::add_stroke_point(const bool forced) noexcept
{
    if (!forced && editor().canvas().mouse_speed() <= 0)
        return;

    stroke_.points.push_back(create_stroke_point());
    modify_previous_points_thickness(current_thickness_);
}


void Brush::modify_previous_points_thickness(const float thickness) noexcept
{
    const int minimum_index = ((int)stroke_.points.size()) - point_thickness_back_iterating_amount_;

    for (int i = (int)stroke_.points.size() - 1; i > minimum_index && i >= 0; i--)
        stroke_.points[i].thickness = thickness;
}


StrokePoint Brush::create_stroke_point() const noexcept
{
    return StrokePoint{
        .position = cursor.position(),
        .thickness = current_thickness_,
        .color = color_
    };
}




void Brush::on_got_active() noexcept
{
    add_stroke_point(true);
}


void Brush::on_got_inactive() noexcept
{
    editor().add_stroke(stroke_);
    stroke_.points.clear();
}




void Brush::draw() noexcept
{
    body.draw();
}




Vector2 Brush::position() const noexcept
{
    return active() ? cursor.position() : editor().canvas().mouse_position();
}