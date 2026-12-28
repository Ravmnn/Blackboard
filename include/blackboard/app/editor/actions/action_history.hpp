#pragma once

#include <cstddef>
#include <memory>
#include <optional>
#include <vector>

#include <blackboard/app/editor/actions/action.hpp>




namespace bb::editor
{




class ActionHistory
{
private:
    std::vector<std::unique_ptr<Action>> actions_;
    std::size_t position_ = 0;
    std::optional<std::size_t> saved_position_;


public:
    void execute(std::unique_ptr<Action> action);
    void undo();
    void redo();
    void clear() noexcept;


    void mark_saved() noexcept { saved_position_ = position_; }
    [[nodiscard]] bool is_at_saved_position() const noexcept { return saved_position_ == position_; }
};




}
