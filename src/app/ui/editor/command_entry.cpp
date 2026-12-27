#include <blackboard/app/ui/editor/command_entry.hpp>

#include <cctype>

#include <algorithm>
#include <utility>




using bb::editor::CommandEntry;




CommandEntry::CommandEntry(std::string name, Action action, const ui::TextStyle& text_style, const ui::ButtonStateStyle& button_style) noexcept :
    TextButton({}, {}, std::move(name), text_style, ui::Style::override(button_style, [](ui::RoundedRectangleStyle& state)
    {
        state.color = { 255, 255, 255, 0 };
        state.radius = 0;
        state.outline_thickness = 0;
    })),

    action_(std::move(action))
{
    state_style.hovered->color.a = state_style.pressed->color.a = 5;

    layout = ui::LayoutSpec{ .width = ui::LayoutSize::fill(), .height = ui::LayoutSize::fixed(34) };
    padding = ui::Insets::symmetric(0, 12);

    text.layout->horizontal = ui::Alignment::Start;
    text.layout->width = ui::LayoutSize::fill();
    text.overflow = ui::TextOverflow::EllipseEnd;
}




bool CommandEntry::matches(std::string_view query) const noexcept
{
    const auto same_letter = [](unsigned char first, unsigned char second) { return std::tolower(first) == std::tolower(second); };
    return query.empty() || !std::ranges::search(text.text(), query, same_letter).empty();
}


void CommandEntry::execute() noexcept
{
    if (accepts_interaction() && action_)
        action_();
}
