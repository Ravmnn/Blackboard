#pragma once

#include <string>
#include <string_view>

#include <blackboard/app/ui/editor/command_entry.hpp>
#include <blackboard/ui/components/layout_frame.hpp>




namespace bb
{
    struct Action;
}


namespace bb::editor
{




class CommandList : public ui::LayoutFrame
{
private:
    std::string query_;
    ui::Text* empty_message_ = nullptr;

    bool is_expanded_ = false;


public:
    Event<> command_selected;


    explicit CommandList(const ui::RoundedRectangleStyle& style = {}) noexcept;


    void add_command(const Action& action) noexcept;
    void filter(std::string_view query) noexcept;
    void move_selection(bool backwards) noexcept;
    void execute_selection() noexcept;


    [[nodiscard]] bool is_expanded() const noexcept { return is_expanded_; }

    void toggle_expansion() noexcept;
    void expand() noexcept;
    void shrink() noexcept;


protected:
    void initialize() noexcept override;


private:
    void update_matches() noexcept;
    void select_entry(const CommandEntry* selected) noexcept;

    void set_command_entries_show_details(bool show) noexcept;
};




}
