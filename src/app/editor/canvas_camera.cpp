#include <blackboard/app/editor/canvas_camera.hpp>

#include <blackboard/app/editor/canvas.hpp>




using
bb::animation::Interpolate,
bb::editor::CanvasCamera;




CanvasCamera::CanvasCamera(const Canvas& canvas, const float min_zoom, const float max_zoom, const float zoom_factor) noexcept :
    zoom_interpolation_(target_camera_.zoom, 5),

    canvas(canvas),
    min_zoom(min_zoom),
    max_zoom(max_zoom),
    zoom_factor(zoom_factor)
{
    reset_view();
}




void CanvasCamera::update() noexcept
{
    camera_.offset = target_camera_.offset = { (float)GetScreenWidth() / 2.0f, (float)GetScreenHeight() / 2.0f };

    update_dragging();
    update_zoom();
    update_interpolation();
}


void CanvasCamera::reset_view() noexcept
{
    target_camera_.target = { };
    target_camera_.zoom = 1;
    camera_ = target_camera_;

    zoom_interpolation_.set_value_immediately(target_camera_.zoom);
    mouse_delta_after_zoom_ = { };
    zoom_anchor_ = camera_.offset;
}


void CanvasCamera::update_dragging() noexcept
{
    if (disable_move)
        return;

    if (canvas.captures_button(MOUSE_BUTTON_MIDDLE) && canvas.middle_button.is_button_down())
        target_camera_.target += MousePositionProvider::screen().mouse_delta() / target_camera_.zoom * -1;
}


void CanvasCamera::update_zoom() noexcept
{
    if (disable_zoom || !canvas.scrolled())
        return;

    const float zoom = target_camera_.zoom;
    const float next_zoom = Clamp(zoom + (float)canvas.scroll_value() * zoom * zoom_factor, min_zoom, max_zoom);
    mouse_delta_after_zoom_ = { };
    if (next_zoom == zoom)
        return;

    zoom_anchor_ = canvas.screen_mouse_position();
    const Vector2 mouse_world = GetScreenToWorld2D(zoom_anchor_, target_camera_);
    target_camera_.zoom = next_zoom;
    mouse_delta_after_zoom_ = mouse_world - GetScreenToWorld2D(zoom_anchor_, target_camera_);
    target_camera_.target += mouse_delta_after_zoom_;
}


void CanvasCamera::update_interpolation() noexcept
{
    // Ease pan separately so zoom keeps the canvas point under the cursor fixed on every frame.
    const Vector2 current_anchor = GetScreenToWorld2D(zoom_anchor_, camera_);
    const Vector2 target_anchor = GetScreenToWorld2D(zoom_anchor_, target_camera_);
    const Vector2 anchor = Interpolate::exponential(current_anchor, target_anchor, 0.005f, 6);

    camera_.zoom = zoom_interpolation_.set_target_and_update(target_camera_.zoom);
    camera_.target += anchor - GetScreenToWorld2D(zoom_anchor_, camera_);
}




Rectangle CanvasCamera::bounding_box() const noexcept
{
    const Vector2 screen_size = Vector2{ (float)GetScreenWidth(), (float)GetScreenHeight() };

    const Vector2 topLeft = GetScreenToWorld2D({ 0, 0 }, camera_) - bounds_expansion;
    const Vector2 bottomRight = GetScreenToWorld2D(screen_size, camera_) + bounds_expansion * 2;

    return Rectangle { topLeft.x, topLeft.y, bottomRight.x - topLeft.x, bottomRight.y - topLeft.y };
}
