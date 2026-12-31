#include <blackboard/ui/components/scroll_frame.hpp>




using bb::ui::ScrollFrame;




ScrollFrame::ScrollFrame(ScrollBars bars, const ScrollStyle& style, const RoundedRectangleStyle& frame_style) noexcept :
    Frame(std::make_unique<Scroll>(bars, style), frame_style)
{
}


ScrollFrame::ScrollFrame(Vector2 position, Vector2 size, ScrollBars bars,
    const ScrollStyle& style, const RoundedRectangleStyle& frame_style) noexcept :
    Frame(position, size, std::make_unique<Scroll>(bars, style), frame_style)
{
}
