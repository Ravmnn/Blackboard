    #include <blackboard/app/editor/actions/action_history.hpp>

#include <utility>




using bb::editor::ActionHistory;




void ActionHistory::execute(std::unique_ptr<Action> action)
{
    // Committing the action must not allocate after it changes the editor.
    if (position_ == actions_.capacity())
        actions_.reserve(actions_.capacity() * 2 + 1);

    if (!action->execute())
        return;

    actions_.resize(position_);
    actions_.push_back(std::move(action));
    ++position_;
}


void ActionHistory::undo()
{
    if (position_ == 0)
        return;

    actions_[position_ - 1]->revert();
    --position_;
}


void ActionHistory::redo()
{
    if (position_ < actions_.size() && actions_[position_]->execute())
        ++position_;
}


void ActionHistory::clear() noexcept
{
    actions_.clear();
    position_ = 0;
}
