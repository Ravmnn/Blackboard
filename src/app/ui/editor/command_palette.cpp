#include <blackboard/app/ui/editor/command_palette.hpp>

#include <utility>

#include <raylib.h>

#include <blackboard/app/app.hpp>
#include <blackboard/ui/context.hpp>




using
bb::ui::LayoutSize,
bb::ui::LayoutSpec,
bb::editor::CommandInput,
bb::editor::CommandList,
bb::editor::CommandPalette;




CommandInput::CommandInput(const ui::LineTextInputStateStyle& style) noexcept
    : ui::LineTextInputFrame({}, Size, "Type in command...",
        ui::Style::override(style, [](ui::LineTextInputStyle& state)
        {
            state.background.radius = Size.y / 2;
            state.text.font_size = 22;
        }))
{
    layout = LayoutSpec::centered();
    layout->width = LayoutSize::percent(0.4);

    content.padding = ui::Insets::symmetric(0, 16);
}




CommandList::CommandList(const ui::RoundedRectangleStyle& style) noexcept :
    ui::LayoutFrame(ui::Layout::Direction::Column, { }, style)
{
    padding = ui::Insets::symmetric(8, 6); // Keep the row viewport inside the panel's antialiased edge, even while resizing.

    layout = LayoutSpec::centered();
    layout->width = LayoutSize::percent(0.5);
    layout->animate_size = true;
    layout->animate_position = true;
}


void CommandList::initialize() noexcept
{
    auto message = context->factory.create_text(Vector2{}, "No matching commands");
    message->layout = LayoutSpec::centered();
    message->overflow = ui::TextOverflow::EllipseEnd;
    empty_message_ = message.get();
    content.add_child(std::move(message));
    update_matches();
}


void CommandList::add_command(std::string name, CommandEntry::Action action) noexcept
{
    if (!action)
        return;

    auto entry = context->factory.create_text_button<CommandEntry>(std::move(name), [this, action = std::move(action)]
    {
        command_selected.trigger(); // Close the palette before the action can change window focus.
        action();
    });
    content.add_child(std::move(entry));
    update_matches();
}


void CommandList::filter(std::string_view query) noexcept
{
    query_ = query;
    update_matches();
}


void CommandList::update_matches() noexcept
{
    bool has_match = false;
    for (const auto& child : content.children())
        if (auto* entry = child->as<CommandEntry>())
        {
            entry->visible = entry->matches(query_);
            has_match |= entry->visible;
        }

    if (empty_message_)
        empty_message_->visible = !has_match;
}


void CommandList::execute_first_match() noexcept
{
    for (const auto& child : content.children())
        if (auto* entry = child->as<CommandEntry>(); entry && entry->accepts_interaction())
        {
            entry->execute();
            return;
        }
}




CommandPalette::CommandPalette(Component& focus_to_restore) noexcept :
    Popup(Direction::Column, Metrics::centered()),
    focus_to_restore_(focus_to_restore)
{
    metrics.vertical = Alignment::Start;

    metrics.spacing = 10;
    layout->width = LayoutSize::fill();
    layout->height = LayoutSize::fill();
    layout->animate_size = true;
    layout->animate_position = true;
}


void CommandPalette::initialize() noexcept
{
    add_child(context->factory.create_line_text_input_frame<CommandInput>());
    add_child(context->factory.create_layout_frame<CommandList>());

    input = get_child<CommandInput>();
    input->relative_position.set_value_immediately(HiddenInputPosition);

    list = get_child<CommandList>();
    list->relative_position.set_value_immediately(HiddenListPosition);
    list->command_selected.subscribe([this] { hide(); });
    list->add_command("Toggle Fullscreen", &ToggleFullscreen);
    list->add_command("Minimize Window", &MinimizeWindow);
    list->add_command("Exit Application", &App::request_exit);

    input->content.text_changed.subscribe([this](const std::string& query) { list->filter(query); });
    input->content.submitted.subscribe([this](const std::string& query)
    {
        if (!query.empty())
            list->execute_first_match();
    });
}


void CommandPalette::on_show() noexcept
{
    input->content.set_text({});
    input->relative_position = ShownInputPosition;
    list->relative_position = ShownListPosition;
    list->set_opacity(255);
    list->content.visible = true;

    context->set_focus_to(&input->content);
}


void CommandPalette::on_hide() noexcept
{
    input->relative_position = HiddenInputPosition;
    list->relative_position = HiddenListPosition;
    list->set_opacity(0);
    list->content.visible = false;
}
