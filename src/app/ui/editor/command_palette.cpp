#include <blackboard/app/ui/editor/command_palette.hpp>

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
    layout->width = LayoutSize::percent( 0.4);

    content.clear_on_submit = true;
    content.padding = ui::Insets::symmetric(0, 16);
}


bb::ui::LineTextInputStateStyle CommandInput::pill_style(ui::LineTextInputStateStyle style) noexcept
{
    ui::Style::for_each_state(style, [](ui::LineTextInputStyle& state)
    {
        state.background.radius = Size.y / 2;
        state.text.font_size = 22;
    });

    return style;
}




CommandList::CommandList(const ui::RoundedRectangleStyle& style) noexcept :
    ui::LayoutFrame(ui::Layout::Direction::Row, ui::Layout::Metrics::centered(), style)
{
    layout = LayoutSpec::centered();
    layout->width = LayoutSize::percent(0.5);
    layout->height = LayoutSize::percent(0.4);
}








CommandPalette::CommandPalette(Component& focus_to_restore) noexcept :
    Popup(Direction::Column, Metrics::centered()),
    focus_to_restore_(focus_to_restore)
{
    metrics.vertical = Alignment::Start;

    metrics.spacing = 10;
    layout->width = LayoutSize::fill();
    layout->height = LayoutSize::fill();
}


void CommandPalette::initialize() noexcept
{
    add_child(context->factory.create_line_text_input_frame<CommandInput>());
    add_child(context->factory.create_layout_frame<CommandList>());

    input = get_child<CommandInput>();
    input->relative_position.set_value_immediately(HiddenInputPosition);
    input->content.submitted.subscribe([this](const std::string&) { hide(); });

    list = get_child<CommandList>();
    list->relative_position.set_value_immediately(HiddenListPosition);
}


void CommandPalette::on_show() noexcept
{
    input->relative_position = ShownInputPosition;
    list->relative_position = ShownListPosition;
    list->set_opacity(255);

    context->set_focus_to(&input->content);
}


void CommandPalette::on_hide() noexcept
{
    input->relative_position = HiddenInputPosition;
    list->relative_position = HiddenListPosition;
    list->set_opacity(0);
}
