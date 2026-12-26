#include <blackboard/ui/components/layout_frame.hpp>




using bb::ui::LayoutFrame;




LayoutFrame::LayoutFrame(Layout::Direction direction, Vector2 position, Vector2 size, Layout::Metrics metrics, const RoundedRectangleStyle& style) noexcept :
    Frame(position, size, std::make_unique<Layout>(direction, metrics), style)
{
}


LayoutFrame::LayoutFrame(Layout::Direction direction, Layout::Metrics metrics, const RoundedRectangleStyle& style) noexcept :
    LayoutFrame(direction, {}, {}, metrics, style)
{
    layout.emplace();
}
