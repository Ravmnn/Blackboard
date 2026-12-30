#include <blackboard/app/ui/editor/command_palette.hpp>

#include <algorithm>
#include <string>

#include <raylib.h>

#include <blackboard/app/app.hpp>
#include <blackboard/app/ui/editor/command_entry.hpp>
#include <blackboard/ui/context.hpp>
#include <blackboard/ui/layout_spec.hpp>




using
bb::ui::LayoutSize,
bb::editor::CommandPalette;




CommandPalette::CommandPalette(Component& focus_to_restore) noexcept :
    Popup(Direction::Column, Metrics::centered()),
    focus_to_restore_(focus_to_restore)
{
    metrics = Metrics::aligned(ui::Alignment::Center, ui::Alignment::Start);

    metrics.spacing = 10;

    layout->width = LayoutSize::fill();
    layout->height = LayoutSize::fill();
    layout->width.min = 700;
    layout->height.min = 500;

    layout->horizontal = ui::Alignment::Center;
    layout->animate_size = true;
    layout->animate_position = true;
}


void CommandPalette::initialize() noexcept
{
    top_layout = &add_child(context->factory.create_layout(Direction::Row, Layout::Metrics::centered()));
    top_layout->metrics.spacing = 4;
    top_layout->layout->width = LayoutSize::percent(0.4);
    top_layout->clip_children = false;

    top_layout->relative_position.set_value_immediately(HiddenTopLayoutPosition);




    input = &top_layout->add_child(context->factory.create_line_text_input_frame<CommandInput>());

    input->content.text_changed.subscribe([this](const std::string& query) { list->filter(query); }, "blackboard.command_palette.input.text_changed_callback");
    input->content.submitted.subscribe([this](const std::string&) { list->execute_selection(); }, "blackboard.command_palette.input.submitted_callback");
    input->keybindings.bind("blackboard.command_palette.list.previous", { KEY_UP }, [this] { list->move_selection(true); }, true);
    input->keybindings.bind("blackboard.command_palette.list.next", { KEY_DOWN }, [this] { list->move_selection(false); }, true);

    input->content.keep_focus_on_outside_press = [this]
    {
        return std::ranges::any_of(context->components_with_mouse_input(), [this](Component* component)
        {
            const auto* entry = component->as<CommandEntry>();
            return entry && entry->is_child_of(*list) && entry->captures_button(CommandEntry::MainButtonId);
        });
    };




    list = &add_child(context->factory.create_layout_frame<CommandList>());

    list->relative_position.set_value_immediately(HiddenListPosition);
    list->command_selected.subscribe([this] { hide(); }, "blackboard.command_palette.list.command_selected_callback");
    register_default_commands();
}


void CommandPalette::register_default_commands() const noexcept
{
    for (const auto& action : App::actions->all())
        list->add_command(action);
}




void CommandPalette::toggle_expansion() noexcept
{
    const bool was_expanded = is_shown() ? list->is_expanded()
        : (has_expansion_before_hide_ ? was_expanded_before_hide_ : list->is_expanded());

    show();
    if (was_expanded)
        list->shrink();
    else
        list->expand();

    has_expansion_before_hide_ = false;
}


// TODO: f12 takes screenshot
void CommandPalette::show_expanded() noexcept
{
    show();
    list->expand();
}


void CommandPalette::show_shrinked() noexcept
{
    show();
    list->shrink();
}




void CommandPalette::on_show() noexcept
{
    top_layout->relative_position = ShownTopLayoutPosition;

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
    top_layout->relative_position = HiddenTopLayoutPosition;

    list->relative_position = HiddenListPosition;
    list->set_opacity(0);

    // TODO: create Component::opacity, which should be used to multiply the Color::a of a component that has color.
    // The final opacity of a child should be the factor of the final opacity of their parents. There should be a field
    // for disabling the influence of the parent's opacity
    list->content.visible = false;

    was_expanded_before_hide_ = list->is_expanded();
    has_expansion_before_hide_ = true;
    list->shrink();
}
