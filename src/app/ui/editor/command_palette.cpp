#include <blackboard/app/ui/editor/command_palette.hpp>

#include <algorithm>
#include <utility>

#include <raylib.h>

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
    message->padding = ui::Insets::symmetric(3);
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
    bool layout_changed = false;
    CommandEntry* first_match = nullptr;
    for (const auto& child : content.children())
        if (auto* entry = child->as<CommandEntry>())
        {
            const bool matches = entry->matches(query_);
            layout_changed |= entry->visible != matches;
            entry->visible = matches;
            if (!first_match && entry->accepts_interaction())
                first_match = entry;

            entry->set_selected(entry == first_match);
        }

    if (empty_message_)
    {
        const bool show_message = first_match == nullptr;
        layout_changed |= empty_message_->visible != show_message;
        empty_message_->visible = show_message;
    }

    if (layout_changed && context)
        context->request_layout_refresh();
}


void CommandList::move_selection(bool backwards) noexcept
{
    CommandEntry* first_match = nullptr;
    CommandEntry* previous_match = nullptr;
    for (const auto& child : content.children())
    {
        auto* entry = child->as<CommandEntry>();
        if (!entry || !entry->accepts_interaction())
            continue;

        if (!first_match)
            first_match = entry;

        if (previous_match && (backwards ? entry->is_selected() : previous_match->is_selected()))
        {
            select_entry(backwards ? previous_match : entry);
            return;
        }

        previous_match = entry;
    }

    select_entry(backwards ? previous_match : first_match); // Wrap at the ends of the filtered list.
}


void CommandList::select_entry(const CommandEntry* selected) noexcept
{
    for (const auto& child : content.children())
        if (auto* entry = child->as<CommandEntry>())
            entry->set_selected(entry == selected);
}


void CommandList::execute_selection() noexcept
{
    for (const auto& child : content.children())
        if (auto* entry = child->as<CommandEntry>(); entry && entry->is_selected() && entry->accepts_interaction())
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
    register_default_commands();

    input->content.text_changed.subscribe([this](const std::string& query) { list->filter(query); });
    input->content.submitted.subscribe([this](const std::string&) { list->execute_selection(); });
    input->keybindings.bind("blackboard.command_palette.previous", { KEY_UP }, [this] { list->move_selection(true); }, true);
    input->keybindings.bind("blackboard.command_palette.next", { KEY_DOWN }, [this] { list->move_selection(false); }, true);

    input->content.keep_focus_on_outside_press = [this]
    {
        return std::ranges::any_of(context->components_with_mouse_input(), [this](Component* component)
        {
            const auto* entry = component->as<CommandEntry>();
            return entry && entry->is_child_of(*list) && entry->captures_button(CommandEntry::MainButtonId);
        });
    };
}


void CommandPalette::on_show() noexcept
{
    input->relative_position = ShownInputPosition;
    list->relative_position = ShownListPosition;
    list->set_opacity(255);
    list->content.visible = true;

    if (input->content.text().empty())
        list->filter({});
    else
        input->content.set_text({});

    context->set_focus_to(&input->content);
}


void CommandPalette::on_hide() noexcept
{
    input->relative_position = HiddenInputPosition;
    list->relative_position = HiddenListPosition;
    list->set_opacity(0);
    list->content.visible = false;
}
