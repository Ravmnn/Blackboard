#include <blackboard/app/actions.hpp>

#include <blackboard/app/app.hpp>




using bb::Actions;




Actions::Actions(editor::Editor& editor) :
    editor_(editor),
    actions_{
        { "Exit Application", "app", "native", &App::request_exit }
    }
{
}
