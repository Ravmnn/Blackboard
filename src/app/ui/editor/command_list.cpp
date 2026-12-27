#include <blackboard/app/ui/editor/command_list.hpp>

#include <utility>

#include <blackboard/ui/context.hpp>
#include <blackboard/ui/layout_spec.hpp>




using
bb::ui::LayoutSize,
bb::ui::LayoutSpec,
bb::editor::CommandList;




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
