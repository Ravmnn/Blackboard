#include <blackboard/ui/context_component_factory.hpp>

#include <blackboard/ui/context.hpp>




using
bb::ui::Component,
bb::ui::Shape,
bb::ui::RoundedRectangle,
bb::ui::Text,
bb::ui::ContextComponentFactory;




const bb::ui::Style& ContextComponentFactory::theme() const noexcept
{
    return context.style;
}


void ContextComponentFactory::initialize_component_animation(Component& component) const noexcept
{
    component.relative_position = context.style.animation.create_spring(component.relative_position.current);

    if (!component.layout)
        return;

    const auto& layout_animation = context.style.layout_animation;
    auto& animation = component.layout->animation;
    for (auto* spring : { &animation.position, &animation.size })
        *spring = layout_animation.create_spring(spring->target);
}


void ContextComponentFactory::initialize_radial_layout_animation(RadialLayout& layout) const noexcept
{
    initialize_component_animation(layout);
    layout.radius = context.style.animation.create_spring(layout.radius.current);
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


void ContextComponentFactory::initialize_button_animation(Button& button) const noexcept
{
    initialize_rounded_rectangle_animation(button);
    if (auto* label = dynamic_cast<Text*>(button.Button::content()))
        initialize_text_animation(*label);

    if (auto* toggle = button.as<ToggleButton>())
        if (auto* label = dynamic_cast<Text*>(toggle->toggled_content()))
            initialize_text_animation(*label);
}


void ContextComponentFactory::initialize_text_animation(Text& text) const noexcept
{
    initialize_component_animation(text);

    text.font_size = context.style.animation.create_exponential_interpolation(text.font_size.current);
    text.color = context.style.animation.create_exponential_interpolation(text.color.current);
}
