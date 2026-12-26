#include <blackboard/ui/components/rounded_rectangle.hpp>

#include <algorithm>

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
    Shape::update_geometry();
    size.update();
    radius.update();
}


void RoundedRectangle::update_effect() noexcept
{
    update_effect(absolute_position(), box_size());
}


void RoundedRectangle::update_effect(Vector2 position, Vector2 size) noexcept
{
    update_effect(position, size, corner_radius(size), 2);
}


void RoundedRectangle::update_effect(Vector2 position, Vector2 size, float corner, float antialiasing) noexcept
{
    if (!effect_)
        effect_.emplace(); // Embedded rectangles can be constructed before graphics initialization.

    auto& effect = *effect_;
    effect.position = position;
    effect.size = size;
    effect.radius = corner;
    effect.outline_thickness = std::max(0.0f, outline_thickness.current);
    effect.color = color;
    effect.outline_color = outline_thickness.current > 0 ? outline_color.current : color.current;
    effect.antialiasing = antialiasing;
    effect.update();
}




void RoundedRectangle::set_style(const RoundedRectangleStyle& style) noexcept
{
    const auto apply = [](auto& property, const auto& value) noexcept
    {
        if (property.speed > 0)
            property = value;
        else
            property.set_value_immediately(value); // Standalone rectangles may not have animation settings.
    };

    apply(radius, style.radius);
    apply(color, style.color);
    apply(outline_thickness, style.outline_thickness);
    apply(outline_color, style.outline_color);
}


void RoundedRectangle::draw_in(Rectangle bounds) noexcept
{
    if (bounds.width <= 0 || bounds.height <= 0)
        return;
    if (color.current.a == 0 && (outline_thickness.current <= 0 || outline_color.current.a == 0))
        return;

    const Vector2 dimensions{ bounds.width, bounds.height };
    const float half_extent = std::min(dimensions.x, dimensions.y) / 2;
    const float antialiasing = radius.current > 0 ? std::min(1.0f, half_extent / 2) : 0.0f;
    const float corner = std::min(corner_radius(dimensions), half_extent - antialiasing);
    update_effect({ bounds.x + dimensions.x / 2, bounds.y + dimensions.y / 2 }, dimensions, corner, antialiasing);
    draw_both();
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
    Draw::sdf_rounded_rectangle(*effect_);
}


void RoundedRectangle::draw_fill() noexcept
{
    Draw::sdf_rounded_rectangle_fill(*effect_);
}


void RoundedRectangle::draw_outline() noexcept
{
    Draw::sdf_rounded_rectangle_outline(*effect_);
}
