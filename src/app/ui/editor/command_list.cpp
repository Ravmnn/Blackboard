#include <blackboard/app/ui/editor/command_list.hpp>

#include <blackboard/ui/context.hpp>
#include <blackboard/ui/layout_spec.hpp>
#include <blackboard/app/actions.hpp>




using
bb::ui::LayoutSize,
bb::ui::LayoutSpec,
bb::editor::CommandList;




CommandList::CommandList(std::unique_ptr<ui::Scroll> scroll, const ui::RoundedRectangleStyle& style) noexcept :
    Frame(std::move(scroll), style)
{
    content.tolerance = 15;

    padding = ui::Insets::symmetric(8, 6); // Keep the row viewport inside the panel's antialiased edge, even while resizing.
    layout = LayoutSpec::centered();
    layout->animate_position = true;
    layout->animate_size = true;

    shrink();
}


void CommandList::initialize() noexcept
{
    auto message = context->factory.create_text("No matching commands", false);
    message->padding = ui::Insets::symmetric(8, 3);
    message->layout = LayoutSpec::centered();
    message->layout->width = LayoutSize::fill();
    message->text_alignment = ui::Alignment::Center;
    message->overflow = ui::TextOverflow::EllipseEnd;

    empty_message_ = message.get();
    content.add_child(std::move(message));
    update_matches();
}


void CommandList::add_command(const Action& action) noexcept
{
    if (!action.execute)
        return;

    auto& entry = content.add_child(context->factory.create_button<CommandEntry>(action, [this, &action]
    {
        if (action.closes_command_palette)
            command_selected.trigger(); // Close the palette before the action can change window focus.
        action.execute(ActionTrigger::CommandPalette);
    }));

    if (is_expanded_)
        entry.show_details();

    update_matches();
}


void CommandList::filter(std::string_view query) noexcept
{
    query_ = query;
    content.scroll_to({ });
    update_matches();
}


void CommandList::update_matches() noexcept
{
    bool layout_changed = false;
    CommandEntry* first_match = nullptr;
    for (const auto& child : content.content.children())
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
    for (const auto& child : content.content.children())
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
    for (const auto& child : content.content.children())
        if (auto* entry = child->as<CommandEntry>())
            entry->set_selected(entry == selected);

    if (selected)
        reveal_entry(*selected);
}


void CommandList::reveal_entry(const CommandEntry& entry) noexcept
{
    const auto bounds = entry.absolute_bounding_box();
    const float top = bounds.y - content.content.top_left_absolute_position().y;
    const float bottom = top + bounds.height;
    const float height = content.box_size().y;
    auto offset = content.offset();
    if (top < offset.y)
        offset.y = top;
    else if (bottom > offset.y + height)
        offset.y = bottom - height;

    content.scroll_to(offset);
}


void CommandList::execute_selection() noexcept
{
    for (const auto& child : content.content.children())
        if (auto* entry = child->as<CommandEntry>(); entry && entry->is_selected() && entry->accepts_interaction())
        {
            entry->execute();
            return;
        }
}




void CommandList::toggle_expansion() noexcept
{
    if (!is_expanded_)
        expand();
    else
        shrink();
}


void CommandList::expand() noexcept
{
    layout->width = LayoutSize::percent(0.9);
    layout->height = LayoutSize::percent(0.9);
    layout->width.min = 1000;
    layout->height.min = 700;
    is_expanded_ = true;

    set_command_entries_show_details(true);
}


void CommandList::shrink() noexcept
{
    layout->width = LayoutSize::percent(0.5);
    layout->height = LayoutSize::content();
    layout->height.min = 30;
    layout->height.max = 350;
    is_expanded_ = false;

    set_command_entries_show_details(false);
}




void CommandList::set_command_entries_show_details(const bool show) noexcept
{
    for_each_children_recursive<CommandEntry>([show] (CommandEntry* const entry) {
        if (show)
            entry->show_details();
        else
            entry->hide_details();
    });
}
