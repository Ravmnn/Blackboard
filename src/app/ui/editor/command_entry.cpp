#include <blackboard/app/ui/editor/command_entry.hpp>

#include <cctype>

#include <algorithm>
#include <utility>

#include <blackboard/app/ui/default_ui_style.hpp>
#include <blackboard/ui/components/text.hpp>




using bb::editor::CommandEntry;




CommandEntry::CommandEntry(std::string name, Action action, const ui::ButtonStateStyle& button_style) noexcept :
    Button(
        Label{ std::move(name) },
        ui::Style::override(button_style, [](ui::ButtonStyle& state) {
            state.label.font_size = 20;
            state.background.color = { 255, 255, 255, 0 }; // Keep the same RGB so the highlight fades without changing hue.
            state.background.radius = 0;
            state.background.outline_thickness = 0;
        })),

    action_(std::move(action))
{
    for (auto* state : { &state_style.hovered, &state_style.pressed })
        if (*state)
            (*state)->background.color.a = 5;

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

    const auto& style = style_for(state_style);
    color = selected_ && state_style.hovered ? state_style.hovered->background.color : style.background.color;
    if (auto* text = text_content())
        text->color = selected_ ? app::DefaultUiStyle::accent : style.label.color;
}


void CommandEntry::execute() noexcept
{
    if (accepts_interaction() && action_)
        action_();
}
