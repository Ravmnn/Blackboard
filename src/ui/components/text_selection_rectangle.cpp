#include <blackboard/ui/components/text_selection_rectangle.hpp>

#include <blackboard/draw.hpp>




using bb::ui::TextSelectionRectangle;




void TextSelectionRectangle::draw(Rectangle bounds) noexcept
{
    const float radius = std::clamp(style.radius, 0.0f, std::min(bounds.width, bounds.height) / 2);
    Draw::rounded_rectangle(bounds, radius, style.color);
    if (style.outline_thickness > 0)
        Draw::rounded_rectangle_outline(bounds, radius, style.outline_thickness, style.outline_color);
}
