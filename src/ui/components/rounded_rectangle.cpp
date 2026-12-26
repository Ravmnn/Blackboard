#include <blackboard/ui/components/rounded_rectangle.hpp>

#include <rlgl.h>

#include <blackboard/draw.hpp>
#include <blackboard/rendering/stencil.hpp>
#include <blackboard/ui/components/component_stencil.hpp>




using
bb::Draw,
bb::rendering::Stencil,
bb::ui::RoundedRectangle;




RoundedRectangle::RoundedRectangle(const Vector2& position, const Vector2& size, const RoundedRectangleStyle& style) noexcept
    : Shape(position, style.color, style.outline_thickness, style.outline_color),

    size(size),
    radius(style.radius)
{
}




float RoundedRectangle::corner_radius() const noexcept
{
    return corner_radius(box_size());
}


float RoundedRectangle::corner_radius(Vector2 bounds_size) const noexcept
{
    return std::max(0.0f, std::min({ radius.current, bounds_size.x / 2, bounds_size.y / 2 }));
}


void RoundedRectangle::update_geometry() noexcept
{
    Component::update_geometry();
    size.update();
    radius.update();
}


void RoundedRectangle::update_effect() noexcept
{
    update_effect(absolute_position(), box_size());
}


void RoundedRectangle::update_effect(Vector2 position, Vector2 size) noexcept
{
    effect_.position = position;
    effect_.size = size;
    effect_.radius = corner_radius(size);
    effect_.outline_thickness = outline_thickness;
    effect_.color = color;
    effect_.outline_color = outline_color;

    effect_.update();
}




void RoundedRectangle::draw_self() noexcept
{
    update_effect(); // A disabled component can still be resized by its parent.
    const uint8_t stencil_id = this->stencil_id();

    Stencil::disable_color();
    Stencil::begin_write(GL_EQUAL, stencil_id, GL_INCR);
    draw_fill();

    Stencil::begin_write(GL_EQUAL, stencil_id - 1, GL_DECR);
    draw_outline();

    Stencil::begin_write(GL_LEQUAL, stencil_id, GL_KEEP);
    Stencil::enable_color();

    draw_both();
}


void RoundedRectangle::draw_both() noexcept
{
    Draw::sdf_rounded_rectangle(effect_);
}


void RoundedRectangle::draw_fill() noexcept
{
    Draw::sdf_rounded_rectangle_fill(effect_);
}


void RoundedRectangle::draw_outline() noexcept
{
    Draw::sdf_rounded_rectangle_outline(effect_);
}
