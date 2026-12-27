#pragma once

#include <string>
#include <string_view>

#include <blackboard/app/ui/editor/command_entry.hpp>
#include <blackboard/ui/components/layout_frame.hpp>




namespace bb::editor
{




class CommandList : public ui::LayoutFrame
{
private:
    std::string query_;
    ui::Text* empty_message_ = nullptr;


public:
    Event<> command_selected;


    explicit CommandList(const ui::RoundedRectangleStyle& style = {}) noexcept;


    void add_command(std::string name, CommandEntry::Action action) noexcept;
    void filter(std::string_view query) noexcept;
    void move_selection(bool backwards) noexcept;
    void execute_selection() noexcept;


protected:
    void initialize() noexcept override;


private:
    void update_matches() noexcept;
    void select_entry(const CommandEntry* selected) noexcept;
};




}
