#include <blackboard/ui/components/shape.hpp>

#include <blackboard/ui/components/component_stencil.hpp>




using bb::ui::Shape;




Shape::Shape(const Color& color, float outline_thickness, const Color& outline_color) noexcept :
    Shape({ }, color, outline_thickness, outline_color)
{
    layout.emplace();
}


Shape::Shape(const Vector2& position, const Color& color, const float outline_thickness, const Color& outline_color) noexcept
    : Component(position),

    color(color),
    outline_thickness(outline_thickness),
    outline_color(outline_color)
{
    register_animation(this->color);
    register_animation(this->outline_thickness);
    register_animation(this->outline_color);
}
