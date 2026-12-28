#include <blackboard/app/actions.hpp>

#include <portable-file-dialogs.h>

#include <blackboard/app/app.hpp>
#include <blackboard/debug/logger.hpp>




using bb::Actions;




Actions::Actions(editor::Editor& editor) :
    actions_{
        { "Exit Application", "app", "native", &App::request_exit },
        { "Save Document", "document", "native", [&editor] { editor.save_document(); } },
        { "Save Document As", "document", "native", [&editor] { editor.save_document_as(); } },
        { "Open Document", "document", "native", [&editor] { editor.open_document(); } },
        { "New Document", "document", "native", [&editor] { editor.new_document(); } }
    }

{
}
