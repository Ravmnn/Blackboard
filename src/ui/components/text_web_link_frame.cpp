#include <blackboard/ui/components/text_web_link_frame.hpp>




using bb::ui::TextWebLinkFrame;




TextWebLinkFrame::TextWebLinkFrame(Vector2 position, Vector2 size, std::string text, std::string url, bool selectable,
    const TextLinkStateStyle& style, const RoundedRectangleStyle& frame_style) noexcept :
    Frame(position, size, std::make_unique<TextWebLink>(Vector2{}, std::move(text), std::move(url), selectable, style), frame_style)
{
}
