#include <blackboard/app/ui/editor/command_entry.hpp>

#include <cctype>

#include <algorithm>

#include <blackboard/ui/context.hpp>
#include <blackboard/ui/keybinding_formatter.hpp>
#include <blackboard/ui/components/text.hpp>
#include <blackboard/app/actions.hpp>
#include <blackboard/app/ui/default_ui_style.hpp>




using
bb::ui::Layout,
bb::editor::CommandEntry;




CommandEntry::CommandEntry(const Action& action, std::function<void()> custom_execute, const ui::ButtonStateStyle& button_style) noexcept :
    Button(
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
}


void CommandEntry::initialize() noexcept
{
    const auto row_metrics = Layout::Metrics::aligned(ui::Alignment::Start, ui::Alignment::Center);
    auto row = context->factory.create_layout(Layout::Direction::Row, row_metrics);
    row->layout = ui::LayoutSpec{ .width = ui::LayoutSize::fill(), .height = ui::LayoutSize::fill() };
    row->metrics.spacing = 25;

    name_text_ = &row->add_child(context->factory.create_text(action_.name, false));
    name_text_->set_style(state_style.normal.label);
    name_text_->layout->width = ui::LayoutSize::fill();
    name_text_->overflow = ui::TextOverflow::EllipseEnd;

    auto& details_layout = row->add_child(context->factory.create_layout(Layout::Direction::Row, row_metrics));
    details_layout.metrics.spacing = 35;

    type_text_ = &details_layout.add_child(context->factory.create_text(action_.type, false));
    type_text_->text_alignment = ui::Alignment::End;

    origin_text_ = &details_layout.add_child(context->factory.create_text(action_.origin, false));
    origin_text_->text_alignment = ui::Alignment::End;
    origin_text_->layout->width = ui::LayoutSize::fixed(100);


    std::string keybindings = !action_.keybindings.empty() ? ui::KeybindingFormatter::format(action_.keybindings.front()) : "";

    auto& keybinding_text = details_layout.add_child(context->factory.create_text(std::move(keybindings), false));
    keybinding_text.layout->width = ui::LayoutSize::fixed(300); // Reserve the column even when there is no shortcut.
    keybinding_text.relative_position.set_value_immediately({ 35, 0 });
    keybinding_text.text_alignment = ui::Alignment::End;
    keybinding_text.color.current.a = keybinding_text.color.target.a = 160;

    auto& more = details_layout.add_child(context->factory.create_text(action_.keybindings.size() > 1 ? "..." : "", false));
    more.text_alignment = ui::Alignment::End;
    more.layout->width = ui::LayoutSize::fixed(20); // Reserve the column even when there is no shortcut.
    more.color.current.a = more.color.target.a = 160;

    more.font_size = keybinding_text.font_size = type_text_->font_size = origin_text_->font_size = 20;

    set_details_visible(details_visible_);
    type_text_->color.finish();
    origin_text_->color.finish();
    update_metadata_layout();
    set_content(std::move(row));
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

    update_metadata_layout();
}


void CommandEntry::update_metadata_layout() noexcept
{
    const bool show = details_visible_ || type_text_->color.current.a != 0 || origin_text_->color.current.a != 0;
    if (type_text_->visible == show)
        return;

    type_text_->visible = origin_text_->visible = show;
    context->request_layout_refresh();
}




bool CommandEntry::matches(std::string_view query) const noexcept
{
    const auto same_letter = [](unsigned char first, unsigned char second) { return std::tolower(first) == std::tolower(second); };
    return query.empty() || !std::ranges::search(action_.name, query, same_letter).empty();
}




void CommandEntry::update_self() noexcept
{
    Button::update_self();

    const auto& style = style_for(state_style);
    color = selected_ && state_style.hovered ? state_style.hovered->background.color : style.background.color;
    if (name_text_)
    {
        name_text_->set_style(style.label);
        name_text_->color = selected_ ? app::DefaultUiStyle::accent : style.label.color;
        update_metadata_layout();
    }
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
