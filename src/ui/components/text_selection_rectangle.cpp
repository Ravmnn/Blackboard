#include <blackboard/ui/components/text_selection_rectangle.hpp>

#include <blackboard/ui/components/component.hpp>




using bb::ui::TextSelectionRectangle;




void TextSelectionRectangle::draw(Rectangle bounds, float opacity) noexcept
{
    auto draw_style = style;
    draw_style.color = Component::modulate_alpha(draw_style.color, opacity);
    draw_style.outline_color = Component::modulate_alpha(draw_style.outline_color, opacity);
    painter_.draw(bounds, draw_style);
}
