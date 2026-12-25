#include <blackboard/ui/context_component_factory.hpp>

#include <blackboard/ui/context.hpp>
#include <blackboard/ui/components/text.hpp>




using
bb::ui::Component,
bb::ui::Shape,
bb::ui::RoundedRectangle,
bb::ui::Text,
bb::ui::Panel,
bb::ui::Button,
bb::ui::ContextComponentFactory;




std::unique_ptr<Panel> ContextComponentFactory::create_panel(Layout::Direction direction, Vector2 position, Vector2 size, Layout::Metrics metrics) const noexcept
{
    auto style = context.style.panel;
    auto component = std::make_unique<Panel>(direction, position, size, metrics, style);

    // TODO: when Panel start to use RoundedRectangle, initialize its animateable properties here

    return component;
}


std::unique_ptr<Panel> ContextComponentFactory::create_panel(Layout::Direction direction, Layout::Metrics metrics) const noexcept
{
    auto style = context.style.panel;
    auto panel = std::make_unique<Panel>(direction, metrics, style);

    initialize_component_animation(*panel);

    return panel;
}




std::unique_ptr<Button> ContextComponentFactory::create_button(const Vector2& position, const Vector2& size) const noexcept
{
    auto style = context.style.button;
    auto button = std::make_unique<Button>(position, size, style);

    initialize_component_animation(*button);
    initialize_shape_animation(*button);
    initialize_rounded_rectangle_animation(*button);

    return button;
}








void ContextComponentFactory::initialize_component_animation(Component& component) const noexcept
{
    component.relative_position = context.style.animation.create_spring(component.relative_position);
}


void ContextComponentFactory::initialize_shape_animation(Shape& shape) const noexcept
{
    shape.color = context.style.animation.create_exponential_interpolation(shape.color);
    shape.outline_color = context.style.animation.create_exponential_interpolation(shape.outline_color);
    shape.outline_thickness = context.style.animation.create_exponential_interpolation(shape.outline_thickness);
}


void ContextComponentFactory::initialize_rounded_rectangle_animation(RoundedRectangle& rectangle) const noexcept
{
    rectangle.size = context.style.animation.create_spring(rectangle.size);
    rectangle.radius = context.style.animation.create_exponential_interpolation(rectangle.radius);
}


void ContextComponentFactory::initialize_text_animation(Text& text) const noexcept
{
    text.font_size = context.style.animation.create_exponential_interpolation(text.font_size);
    text.color = context.style.animation.create_exponential_interpolation(text.color);
}