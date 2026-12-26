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
    : ui::LineTextInputFrame({}, Size, "Type in command...", pill_style(style))
{
    layout = LayoutSpec::centered();
    content.padding = ui::Insets::symmetric(0, 16);
}


bb::ui::LineTextInputStateStyle CommandInput::pill_style(ui::LineTextInputStateStyle style) noexcept
{
    style.normal.background.radius = Size.y / 2;

    for (auto* state : { &style.hovered, &style.pressed, &style.focused, &style.disabled })
        if (*state)
            (*state)->background.radius = style.normal.background.radius;

    return style;
}




CommandList::CommandList(const ui::RoundedRectangleStyle& style) noexcept :
    ui::LayoutFrame(ui::Layout::Direction::Row, ui::Layout::Metrics::centered(), style)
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
    add_child(context->factory.create_line_text_input_frame<CommandInput>());
    add_child(context->factory.create_layout_frame<CommandList>());
}
