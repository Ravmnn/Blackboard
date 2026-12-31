#include <blackboard/app/editor/tools/eraser/eraser.hpp>

#include <blackboard/app/editor/editor.hpp>
#include <blackboard/math/segment.hpp>




using
bb::math::Segment,
bb::editor::StrokeMesh,
bb::editor::Eraser;




Eraser::Eraser(EditorEnvironment& environment) noexcept : Tool(environment),
    body(*this)
{}




void Eraser::update() noexcept
{
    Tool::update();

    body.update();
    last_position_ = position();
}


void Eraser::update_when_active() noexcept
{
    if (got_active.triggered())
        last_position_ = position();

    update_strokes_to_remove();
}


void Eraser::update_strokes_to_remove() noexcept
{
    const Segment segment = { last_position_, this->position() };

    while (StrokeMesh* const stroke = editor().get_stroke_intersecting_segment(segment))
        add_stroke_to_remove_queue(*stroke);
}




void Eraser::on_got_inactive() noexcept
{
    if (environment.left_button.release.triggered())
        update_strokes_to_remove();

    remove_strokes_in_remove_queue();
}




void Eraser::draw() noexcept
{
    body.draw();
}




Vector2 Eraser::position() const noexcept
{
    const auto& canvas = editor().canvas();
    return canvas.map_point_using_interpolated_camera(canvas.screen_mouse_position());
}




void Eraser::add_stroke_to_remove_queue(StrokeMesh& stroke) noexcept
{
    stroke.fade = true;

    if (!std::ranges::contains(strokes_to_remove_, &stroke))
        strokes_to_remove_.push_back(&stroke);
}


void Eraser::remove_strokes_in_remove_queue() noexcept
{
    editor().remove_strokes(strokes_to_remove_);
    strokes_to_remove_.clear();
}


void Eraser::forget_stroke(const StrokeMesh& mesh) noexcept
{
    std::erase(strokes_to_remove_, &mesh);
}
