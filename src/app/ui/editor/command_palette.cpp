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
    layout->clamp_alignment = false;
    layout->animate_size = true;
    layout->animate_position = true;
}


void CommandPalette::initialize() noexcept
{
    add_child(context->factory.create_line_text_input_frame<CommandInput>());
    add_child(context->factory.create_layout_frame<CommandList>());
    add_child(context->factory.create_toggle_button());


    input = get_child<CommandInput>();
    input->relative_position.set_value_immediately(HiddenInputPosition);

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


    list = get_child<CommandList>();
    list->relative_position.set_value_immediately(HiddenListPosition);
    list->command_selected.subscribe([this] { hide(); });
    register_default_commands();


    fullscreen = get_child<ui::ToggleButton>();
    fullscreen->relative_position.set_value_immediately(HiddenFullscreenButtonPosition);
}


void CommandPalette::register_default_commands() const noexcept
{
    for (const auto& action : App::actions->all())
        list->add_command(action.name, action.execute);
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
