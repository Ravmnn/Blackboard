#include <blackboard/app/ui/editor/command_entry.hpp>

#include <cctype>

#include <algorithm>

#include <blackboard/ui/context.hpp>
#include <blackboard/ui/components/text.hpp>
#include <blackboard/app/actions.hpp>
#include <blackboard/app/ui/default_ui_style.hpp>




using
bb::ui::Layout,
bb::editor::CommandEntry;




CommandEntry::CommandEntry(const Action& action, std::function<void()> custom_execute, const ui::ButtonStateStyle& button_style) noexcept :
    Button(
        Label{ action.name },
        ui::Style::override(button_style, [](ui::ButtonStyle& state) {
            state.label.font_size = 20;
            state.background.color = { 255, 255, 255, 0 }; // Keep the same RGB so the highlight fades without changing hue.
            state.background.radius = 0;
            state.background.outline_thickness = 0;
        })),

    action_(action),
    custom_execute_(std::move(custom_execute))
{
    for (auto* state : { &state_style.hovered, &state_style.pressed })
        if (*state)
            (*state)->background.color.a = 5;

    layout = ui::LayoutSpec{ .width = ui::LayoutSize::fill(), .height = ui::LayoutSize::fixed(28) };
    padding = ui::Insets::symmetric(0, 12);

    name_text_ = text_content();
    name_text_->layout->horizontal = ui::Alignment::Start;
    name_text_->layout->width = ui::LayoutSize::fill();
    name_text_->overflow = ui::TextOverflow::EllipseEnd;
}


void CommandEntry::initialize() noexcept
{
    details_layout_ = &add_child(context->factory.create_layout(Layout::Direction::Row, Layout::Metrics::centered()));
    details_layout_->layout = ui::LayoutSpec::aligned(ui::Alignment::End, ui::Alignment::Center);
    details_layout_->metrics.spacing = 25;

    type_text_ = &details_layout_->add_child(context->factory.create_text({}, action_.type));
    origin_text_ = &details_layout_->add_child(context->factory.create_text({}, action_.origin));
    type_text_->font_size = origin_text_->font_size = 20;

    set_details_visible(details_visible_);
    type_text_->color.finish();
    origin_text_->color.finish();
}



void CommandEntry::set_details_visible(bool show) noexcept
{
    details_visible_ = show;
    if (!type_text_)
        return;

    type_text_->color.target.a = origin_text_->color.target.a = show ? 160 : 0;
    if (!visible)
    {
        // Filtered entries do not advance animations and may be shown again after the popup closes.
        type_text_->color.finish();
        origin_text_->color.finish();
    }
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
    if (!accepts_interaction())
        return;

    if (custom_execute_)
        custom_execute_();

    else if (action_.execute)
        action_.execute(ActionTrigger::CommandPalette);
}
