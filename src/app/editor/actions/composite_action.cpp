#include <blackboard/app/editor/actions/composite_action.hpp>

#include <utility>




using bb::editor::CompositeAction;




CompositeAction::CompositeAction(Editor& editor, std::vector<std::unique_ptr<Action>> actions) :
    Action(editor),
    actions_(std::move(actions))
{
    executed_.reserve(actions_.size());
}




bool CompositeAction::execute()
{
    try
    {
        for (const auto& action : actions_)
            if (action->execute())
                executed_.push_back(action.get());
    }
    catch (...)
    {
        revert();
        throw;
    }

    return !executed_.empty();
}


void CompositeAction::revert()
{
    while (!executed_.empty())
    {
        executed_.back()->revert();
        executed_.pop_back();
    }
}
