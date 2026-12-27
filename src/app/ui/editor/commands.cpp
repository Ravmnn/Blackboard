#include <blackboard/app/ui/editor/command_palette.hpp>

#include <raylib.h>

#include <blackboard/app/app.hpp>




using bb::editor::CommandPalette;




void CommandPalette::register_default_commands() noexcept
{
    list->add_command("Toggle Fullscreen", &ToggleFullscreen);
    list->add_command("Minimize Window", &MinimizeWindow);
    list->add_command("Exit Application", &App::request_exit);
}
