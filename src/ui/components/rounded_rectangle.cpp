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




RoundedRectangle::RoundedRectangle(const RoundedRectangleStyle& style) noexcept :
    RoundedRectangle({ }, { }, style)
{
    layout.emplace();
}


RoundedRectangle::RoundedRectangle(const Vector2& position, const Vector2& size, const RoundedRectangleStyle& style) noexcept
    : Shape(position, style.color, style.outline_thickness, style.outline_color),

    size(size),
    radius(style.radius)
{
    Component::set_style(style.component);
    register_animation(this->size);
    register_animation(radius);
}




float RoundedRectangle::corner_radius() const noexcept
{
    const auto bounds_size = box_size();
    return std::max(0.0f, std::min({ radius.current, bounds_size.x / 2, bounds_size.y / 2 }));
}


void RoundedRectangle::update_effect() noexcept
{
    if (!effect_)
        effect_.emplace(); // Components can be constructed before graphics initialization.

    auto& effect = *effect_;
    effect.position = absolute_position();
    effect.size = box_size();
    effect.radius = corner_radius();
    effect.outline_thickness = std::max(0.0f, outline_thickness.current);
    effect.color = color;
    effect.outline_color = outline_thickness.current > 0 ? outline_color.current : color.current;
    effect.update();
}




void RoundedRectangle::set_style(const RoundedRectangleStyle& style) noexcept
{
    Component::set_style(style.component);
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


void RoundedRectangle::begin_stencil() noexcept
{
    Component::begin_stencil();
    update_effect(); // A disabled component can still be resized by its parent.
    const uint8_t stencil_id = this->stencil_id();

    Stencil::disable_color();
    Stencil::begin_write(GL_EQUAL, stencil_id, GL_INCR);
    draw_fill();

    Stencil::begin_write(GL_EQUAL, stencil_id - 1, GL_DECR);
    draw_outline();

    Stencil::begin_write(GL_LEQUAL, stencil_id, GL_KEEP);
    Stencil::enable_color();
}


void RoundedRectangle::draw_self() noexcept
{
    const float opacity = effective_opacity();
    if (opacity <= 0)
        return;

    auto& effect = *effect_;
    // Modulate only the visible pass; child clipping must still use the original stencil.
    if (opacity < 1)
    {
        effect.color.set_value_and_update(modulate_alpha(effect.color.value, opacity));
        effect.outline_color.set_value_and_update(modulate_alpha(effect.outline_color.value, opacity));
    }
    Draw::sdf_rounded_rectangle(effect);
}


void RoundedRectangle::draw_fill() noexcept
{
    // Transparent frames still need a stencil for their children.
    if (color.current.a == 0)
        effect_->color.set_value_and_update(WHITE);
    Draw::sdf_rounded_rectangle_fill(*effect_);
    if (color.current.a == 0)
        effect_->color.set_value_and_update(color.current);
}


void RoundedRectangle::draw_outline() noexcept
{
    Draw::sdf_rounded_rectangle_outline(*effect_);
}
