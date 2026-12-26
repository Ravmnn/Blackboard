#include <blackboard/app/ui/editor/command_palette.hpp>

#include <blackboard/app/ui/default_ui_style.hpp>
#include <blackboard/ui/context.hpp>




using
bb::ui::LayoutSize,
bb::ui::LayoutSpec,
bb::editor::CommandInput,
bb::editor::CommandList,
bb::editor::CommandPalette;




CommandInput::CommandInput(const ui::LineTextInputStateStyle& style) noexcept
    : ui::LineTextInput({}, Size, "Type in command...", style)
{
    layout = LayoutSpec::centered();
    padding = ui::Insets::symmetric(0, 16);
}


bb::ui::LineTextInputStateStyle CommandInput::set_pill_style() noexcept
{
    auto& style_ = state_style;
    style_.normal.background.radius = Size.y / 2;

    for (auto* state : { &style_.hovered, &style_.pressed, &style_.focused, &style_.disabled })
        if (*state)
            (*state)->background.radius = style_.normal.background.radius;

    return style_;
}




CommandList::CommandList(const ui::RoundedRectangleStyle& style) noexcept :
    ui::Panel(Direction::Row, Layout::Metrics::centered(), style)
{
    layout = LayoutSpec::centered();
    layout->width = LayoutSize::fixed(420);
    layout->height = LayoutSize::fixed(240);
}




CommandPalette::CommandPalette() noexcept :
    ui::Layout(Direction::Column, { .spacing = 10, .horizontal = Alignment::Center })
{
    layout = LayoutSpec::centered();
}


void CommandPalette::initialize() noexcept
{
    add_child(context->factory.create_line_text_input<CommandInput>());
    add_child(context->factory.create_panel<CommandList>());
}