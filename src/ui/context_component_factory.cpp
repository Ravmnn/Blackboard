#include <blackboard/ui/context_component_factory.hpp>

#include <blackboard/ui/context.hpp>




using
bb::ui::Component,
bb::ui::Scroll,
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
    const auto& style = context.style.animation;
    component.relative_position = style.create_spring(component.relative_position.current);
    if (style.interpolation_speed > 0)
        for (auto* property : { &component.self_opacity, &component.opacity, &component.self_scale, &component.scale })
            *property = style.create_exponential_interpolation(property->current);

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


void ContextComponentFactory::initialize_scroll_animation(Scroll& scroll) const noexcept
{
    for (auto* bar : { scroll.vertical_bar(), scroll.horizontal_bar() })
        if (bar)
        {
            initialize_rounded_rectangle_animation(*bar);
            initialize_button_animation(bar->thumb);
        }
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
    const auto initialize_content = [this](Component* content)
    {
        if (auto* label = dynamic_cast<Text*>(content))
            initialize_text_animation(*label);
        else if (auto* icon = dynamic_cast<Icon*>(content))
            initialize_component_animation(*icon);
    };

    initialize_content(button.Button::content());
    if (auto* toggle = button.as<ToggleButton>())
        initialize_content(toggle->toggled_content());
}


void ContextComponentFactory::initialize_text_animation(Text& text) const noexcept
{
    initialize_component_animation(text);

    text.font_size = context.style.animation.create_exponential_interpolation(text.font_size.current);
    text.color = context.style.animation.create_exponential_interpolation(text.color.current);
}
