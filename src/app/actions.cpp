#include <blackboard/app/actions.hpp>

#include <blackboard/app/app.hpp>
#include <blackboard/debug/logger.hpp>
#include <blackboard/app/ui/editor/command_palette.hpp>




using bb::Actions;




// TODO: actions should be able to be summoned by a keybinding, captured by Editor
Actions::Actions(editor::Editor& editor) :
    actions_{
        { "Exit Application", "app", "native", &App::request_exit },

        { "Toggle Wide Command Palette", "editor", "native", [&editor] { editor.command_palette->toggle_expansion(); } },
        { "Toggle Command Palette", "editor", "native", [] {
            // TODO: when adding keybinding support for actions, check whether an action was summoned by it or not

                // Does nothing currently.
                // If this is not summoned by a keybinding (meaning it was summoned by the command palette), do nothing; else, toggle.
            } },

        { "Save Document", "document", "native", [&editor] { editor.save_document(); } },
        { "Save Document As", "document", "native", [&editor] { editor.save_document_as(); } },
        { "Open Document", "document", "native", [&editor] { editor.open_document(); } },
        { "New Document", "document", "native", [&editor] { editor.new_document(); } }
    }

{
}
