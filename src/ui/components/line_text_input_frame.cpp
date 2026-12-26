#include <blackboard/ui/components/line_text_input_frame.hpp>




using bb::ui::LineTextInputFrame;




LineTextInputFrame::LineTextInputFrame(Vector2 position, Vector2 size, std::string placeholder, const LineTextInputStateStyle& style) noexcept :
    Frame(position, size, std::make_unique<LineTextInput>(Vector2{}, Vector2{}, std::move(placeholder), style), style.normal.background)
{
    content.hit_radius_ = style.normal.background.radius; // Keep the hit area stable across hover transitions.
}


void LineTextInputFrame::update_self() noexcept
{
    set_style(content.update_state_style().background);
}


void LineTextInputFrame::update_inactive() noexcept
{
    update_self();
    update_geometry();
}
