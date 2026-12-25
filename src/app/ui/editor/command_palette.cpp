#include <blackboard/app/ui/editor/command_palette.hpp>

#include <blackboard/app/ui/default_ui_style.hpp>
#include <blackboard/ui/context.hpp>




using
bb::ui::LayoutSize,
bb::ui::LayoutSpec,
bb::editor::CommandInput,
bb::editor::CommandList,
bb::editor::CommandPalette;




CommandInput::CommandInput() noexcept
    : ui::LineTextInput(pill_style(context.style.line_text_input), {}, Size, "Type in command...")
{
    layout = LayoutSpec::centered();
    padding = ui::Insets::symmetric(0, 16);

    
}


bb::ui::LineTextInputStateStyle CommandInput::pill_style(const ui::LineTextInputStateStyle& style) noexcept
{
    auto style_ = style;
    style_.normal.background.radius = Size.y / 2;

    for (auto* state : { &style_.hovered, &style_.pressed, &style_.focused, &style_.disabled })
        if (*state)
            (*state)->background.radius = 5;

    return style_;
}




CommandList::CommandList() noexcept :
    ui::Panel(Direction::Row, Layout::Metrics::centered())
{
    layout = LayoutSpec::centered();
    layout->width = LayoutSize::fixed(420);
    layout->height = LayoutSize::fixed(240);
}




CommandPalette::CommandPalette() noexcept :
    ui::Layout(Direction::Column, { .spacing = 10, .horizontal = Alignment::Center })
{
    layout = LayoutSpec::centered();
    add_child(std::make_unique<CommandInput>());
    add_child(std::make_unique<CommandList>());
}
