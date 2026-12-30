#include <blackboard/ui/components/window_background.hpp>

#include <blackboard/draw.hpp>




using bb::ui::WindowBackground;




WindowBackground::WindowBackground(const Color color) noexcept :
    Component(Vector2{ }),
    color(color)
{
    clip = false; // A background must not write to the UI stencil.
    arrange();
}




Rectangle WindowBackground::bounding_box() const noexcept
{
    const Vector2 parent_position = parent() ? parent()->absolute_position() : Vector2{};
    return { -parent_position.x, -parent_position.y, (float)GetScreenWidth(), (float)GetScreenHeight() };
}


void WindowBackground::arrange() noexcept
{
    relative_position.set_value_immediately(box_center());
    Component::arrange();
}




void WindowBackground::draw() noexcept
{
    relative_position.set_value_immediately(box_center()); // Drawing can run without an update.
    Component::draw();
}


void WindowBackground::draw_self() noexcept
{
    Draw::rounded_rectangle({ 0, 0, (float)GetScreenWidth(), (float)GetScreenHeight() }, 0, modulate_alpha(color, effective_opacity()));
}
