#include <blackboard/ui/components/text_selection_rectangle.hpp>




using bb::ui::TextSelectionRectangle;




void TextSelectionRectangle::draw(Rectangle bounds) noexcept
{
    painter_.draw(bounds, style);
}
