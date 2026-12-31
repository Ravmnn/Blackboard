#include <blackboard/app/actions.hpp>

#include <algorithm>

#include <blackboard/app/app.hpp>
#include <blackboard/app/ui/editor/command_palette.hpp>




using bb::Actions;




Actions::Actions(editor::Editor& editor) :
    actions_{
        { "Exit Application", "app", "built-in", [](ActionTrigger) { App::request_exit(); } },
        { "Settings", "app", "built-in", [](ActionTrigger) {  } },
        { "About", "app", "built-in", [](ActionTrigger) {  } },


        { "Toggle Wide Command Palette", "editor", "built-in", [&editor](ActionTrigger)
            {
                editor.command_palette->toggle_expansion();
            }, { { .key = KEY_ESCAPE, .shift = true } }, false },

        { "Toggle Command Palette", "editor", "built-in", [&editor](ActionTrigger trigger)
            {
                if (trigger == ActionTrigger::Keybinding)
                    editor.command_palette->toggle(); // The palette already closes when a command is selected.
            }, { { KEY_ESCAPE } } },


        { "Undo", "editor", "built-in", [&editor](ActionTrigger) { editor.undo(); }, { { .key = KEY_Z, .ctrl = true } } },
        { "Redo", "editor", "built-in", [&editor](ActionTrigger) { editor.redo(); }, { { .key = KEY_Z, .ctrl = true, .shift = true }, { .key = KEY_Y, .ctrl = true } } },
        { "Clear Canvas", "editor", "built-in", [&editor](ActionTrigger) { editor.clear_canvas(); } },

        { "Save Document", "document", "built-in", [&editor](ActionTrigger) { editor.save_document(); } },
        { "Save Document As", "document", "built-in", [&editor](ActionTrigger) { editor.save_document_as(); } },
        { "Open Document", "document", "built-in", [&editor](ActionTrigger) { editor.open_document(); } },
        { "New Document", "document", "built-in", [&editor](ActionTrigger) { editor.new_document(); } },

        { "Toggle Stroke Points", "debug", "built-in", [&editor](ActionTrigger) { editor.stroke_debug_renderer.draw_points = !editor.stroke_debug_renderer.draw_points; }, { { KEY_ONE } } },
        { "Toggle Stroke Samples", "debug", "built-in", [&editor](ActionTrigger) { editor.stroke_debug_renderer.draw_samples = !editor.stroke_debug_renderer.draw_samples; }, { { KEY_TWO } } },
        { "Toggle Stroke Edges", "debug", "built-in", [&editor](ActionTrigger) { editor.stroke_debug_renderer.draw_edges = !editor.stroke_debug_renderer.draw_edges; }, { { KEY_THREE } } },
        { "Toggle Wire Mode", "debug", "built-in", [&editor](ActionTrigger) { editor.wire_mode = !editor.wire_mode; }, { { KEY_FOUR } } }
    }

{
}


bool Actions::dispatch_keybinding(ui::KeyChord chord, bool repeated) const
{
    const auto action = std::ranges::find_if(actions_, [chord](const Action& action)
    {
        return action.execute && std::ranges::any_of(action.keybindings, [chord](ui::KeyChord binding) { return binding.matches(chord); });
    });
    if (action == actions_.end())
        return false;

    if (!repeated) // A held key still belongs to the action, but executes only on the initial press.
        action->execute(ActionTrigger::Keybinding);

    return true;
}
