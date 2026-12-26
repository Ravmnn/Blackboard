#include <blackboard/ui/components/shape.hpp>

#include <blackboard/ui/components/component_stencil.hpp>




using bb::ui::Shape;




Shape::Shape(const Vector2& position, const Color& color, const float outline_thickness, const Color& outline_color) noexcept
    : Component(position),

    color(color),
    outline_thickness(outline_thickness),
    outline_color(outline_color)
{}




void Shape::update_geometry() noexcept
{
    Component::update_geometry();

    color.update();
    outline_thickness.update();
    outline_color.update();
}
