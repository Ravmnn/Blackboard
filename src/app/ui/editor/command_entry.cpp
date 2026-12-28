#include <blackboard/app/ui/editor/command_entry.hpp>

#include <cctype>

#include <algorithm>
#include <utility>

#include <blackboard/app/ui/default_ui_style.hpp>
#include <blackboard/ui/components/text.hpp>




using bb::editor::CommandEntry;




CommandEntry::CommandEntry(std::string name, Action action, const ui::TextStyle& text_style, const ui::ButtonStateStyle& button_style) noexcept :
    Button({ }, { },
        ui::Style::override(button_style, [](ui::RoundedRectangleStyle& state) {
            state.color = { 255, 255, 255, 0 }; // Keep the same RGB so the highlight fades without changing hue.
            state.radius = 0;
            state.outline_thickness = 0;
        }),
        Label{ std::move(name), ui::Style::override(text_style, [](ui::TextStyle& style) {
            style.font_size = 20;
        }) }),

    text_style_(text_style),
    action_(std::move(action))
{
    for (auto* state : { &state_style.hovered, &state_style.pressed })
        if (*state)
            (*state)->color.a = 5;

    layout = ui::LayoutSpec{ .width = ui::LayoutSize::fill(), .height = ui::LayoutSize::fixed(28) };
    padding = ui::Insets::symmetric(0, 12);

    auto& text = *text_content();
    text.layout->horizontal = ui::Alignment::Start;
    text.layout->width = ui::LayoutSize::fill();
    text.overflow = ui::TextOverflow::EllipseEnd;
}




bool CommandEntry::matches(std::string_view query) const noexcept
{
    const auto same_letter = [](unsigned char first, unsigned char second) { return std::tolower(first) == std::tolower(second); };
    const auto* text = text_content();
    return query.empty() || (text && !std::ranges::search(text->text(), query, same_letter).empty());
}




void CommandEntry::update_self() noexcept
{
    Button::update_self();

    const auto style = current_style ? (state_style.*current_style).value_or(state_style.normal) : state_style.normal;
    color = selected_ ? state_style.hovered->color : style.color;
    if (auto* text = text_content())
        text->color = selected_ ? app::DefaultUiStyle::accent : text_style_.color;
}


void CommandEntry::execute() noexcept
{
    if (accepts_interaction() && action_)
        action_();
}
