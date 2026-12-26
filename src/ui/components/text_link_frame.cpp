#include <blackboard/ui/components/text_link_frame.hpp>




using bb::ui::TextLinkFrame;




TextLinkFrame::TextLinkFrame(Vector2 position, Vector2 size, std::string text, bool selectable,
    const TextLinkStateStyle& style, const RoundedRectangleStyle& frame_style) noexcept :
    Frame(position, size, std::make_unique<TextLink>(Vector2{}, std::move(text), selectable, style), frame_style)
{
}
