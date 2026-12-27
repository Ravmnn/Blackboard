#include <blackboard/app/ui/editor/command_entry.hpp>

#include <cctype>

#include <algorithm>
#include <utility>




using bb::editor::CommandEntry;




CommandEntry::CommandEntry(std::string name, Action action, const ui::TextStyle& text_style, const ui::ButtonStateStyle& button_style) noexcept :
    TextButton({}, {}, std::move(name),
        ui::Style::override(text_style, [](ui::TextStyle& style) {
            style.font_size = 20;
        }),

        ui::Style::override(button_style, [](ui::RoundedRectangleStyle& state) {
            state.color = { 255, 255, 255, 0 }; // Keep the same RGB so the highlight fades without changing hue.
            state.radius = 0;
            state.outline_thickness = 0;
        })),

    selected_color_(state_style.normal.color),
    action_(std::move(action))
{
    selected_color_.a = 20;

    for (auto* state : { &state_style.hovered, &state_style.pressed })
        if (*state)
            (*state)->color.a = 10;

    layout = ui::LayoutSpec{ .width = ui::LayoutSize::fill(), .height = ui::LayoutSize::fixed(28) };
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


void CommandEntry::update_self() noexcept
{
    TextButton::update_self();

    const auto style = current_style ? (state_style.*current_style).value_or(state_style.normal) : state_style.normal;
    color = selected_ ? selected_color_ : style.color;
}


void CommandEntry::execute() noexcept
{
    if (accepts_interaction() && action_)
        action_();
}
