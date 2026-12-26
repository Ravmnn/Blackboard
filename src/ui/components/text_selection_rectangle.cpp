#include <blackboard/ui/components/text_selection_rectangle.hpp>




using bb::ui::TextSelectionRectangle;




void TextSelectionRectangle::update() noexcept
{
    rectangle_.set_style(style);
    rectangle_.update();
}


void TextSelectionRectangle::draw(Rectangle bounds) noexcept
{
    rectangle_.set_style(style);
    rectangle_.draw_in(bounds);
}
