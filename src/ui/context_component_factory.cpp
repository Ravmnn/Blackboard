#include <blackboard/ui/context_component_factory.hpp>

#include <blackboard/ui/context.hpp>




using
bb::ui::Component,
bb::ui::Shape,
bb::ui::RoundedRectangle,
bb::ui::Panel,
bb::ui::Text,
bb::ui::ContextComponentFactory;




const bb::ui::Style& ContextComponentFactory::theme() const noexcept
{
    return context.style;
}


void ContextComponentFactory::initialize_component_animation(Component& component) const noexcept
{
    component.relative_position = context.style.animation.create_spring(component.relative_position.current);
}


void ContextComponentFactory::initialize_radial_layout_animation(RadialLayout& layout) const noexcept
{
    initialize_component_animation(layout);
    layout.radius = context.style.animation.create_exponential_interpolation(layout.radius.current);
}


void ContextComponentFactory::initialize_shape_animation(Shape& shape) const noexcept
{
    initialize_component_animation(shape);

    shape.color = context.style.animation.create_exponential_interpolation(shape.color.current);
    shape.outline_color = context.style.animation.create_exponential_interpolation(shape.outline_color.current);
    shape.outline_thickness = context.style.animation.create_exponential_interpolation(shape.outline_thickness.current);
}


void ContextComponentFactory::initialize_rounded_rectangle_animation(RoundedRectangle& rectangle) const noexcept
{
    initialize_shape_animation(rectangle);

    rectangle.size = context.style.animation.create_spring(rectangle.size.current);
    rectangle.radius = context.style.animation.create_exponential_interpolation(rectangle.radius.current);
}


void ContextComponentFactory::initialize_panel_animation(Panel& panel) const noexcept
{
    initialize_component_animation(panel);
    initialize_rounded_rectangle_animation(panel.background);
}


void ContextComponentFactory::initialize_text_animation(Text& text) const noexcept
{
    initialize_component_animation(text);

    text.font_size = context.style.animation.create_exponential_interpolation(text.font_size.current);
    text.color = context.style.animation.create_exponential_interpolation(text.color.current);
    initialize_text_selection_animation(text);
}


void ContextComponentFactory::initialize_text_selection_animation(Text& text) const noexcept
{
    if (auto* selection = text.selection_rectangle())
        initialize_rounded_rectangle_animation(selection->rectangle_);
}


void ContextComponentFactory::initialize_line_text_input_animation(LineTextInput& input) const noexcept
{
    initialize_component_animation(input);
    initialize_rounded_rectangle_animation(input.background_);
    initialize_text_selection_animation(input.text_);
}
