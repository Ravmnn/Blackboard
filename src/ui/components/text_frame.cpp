#include <blackboard/ui/components/text_frame.hpp>




using bb::ui::TextFrame;




TextFrame::TextFrame(Vector2 position, Vector2 size, std::string text, bool selectable,
    const TextStyle& style, const RoundedRectangleStyle& frame_style) noexcept :
    Frame(position, size, std::make_unique<Text>(Vector2{}, std::move(text), selectable, style), frame_style)
{
}
