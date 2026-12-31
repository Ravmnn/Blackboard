#include <blackboard/ui/components/icon_frame.hpp>




using bb::ui::IconFrame;




IconFrame::IconFrame(const std::filesystem::path& stem, const IconStyle& style, const RoundedRectangleStyle& frame_style) :
    Frame(std::make_unique<Icon>(stem, style), frame_style)
{
}


IconFrame::IconFrame(Vector2 position, Vector2 size, const std::filesystem::path& stem,
    const IconStyle& style, const RoundedRectangleStyle& frame_style) :
    Frame(position, size, std::make_unique<Icon>(stem, style), frame_style)
{
}


IconFrame::IconFrame(Texture texture, const IconStyle& style, const RoundedRectangleStyle& frame_style) noexcept :
    Frame(std::make_unique<Icon>(texture, style), frame_style)
{
}


IconFrame::IconFrame(Vector2 position, Vector2 size, Texture texture,
    const IconStyle& style, const RoundedRectangleStyle& frame_style) noexcept :
    Frame(position, size, std::make_unique<Icon>(texture, style), frame_style)
{
}
