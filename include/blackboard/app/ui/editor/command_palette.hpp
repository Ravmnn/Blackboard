#pragma once

#include <string>
#include <string_view>

#include <blackboard/app/ui/editor/command_entry.hpp>
#include <blackboard/ui/components/layout_frame.hpp>
#include <blackboard/ui/components/line_text_input_frame.hpp>
#include <blackboard/ui/components/popup.hpp>




namespace bb::editor
{




class CommandInput : public ui::LineTextInputFrame
{
private:
    static constexpr Vector2 Size{ 420, 40 };


public:
    explicit CommandInput(const ui::LineTextInputStateStyle& style = {}) noexcept;
};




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




class CommandPalette : public ui::Popup<ui::Layout>
{
private:
    static constexpr Vector2 HiddenInputPosition{ 0, -100 };
    static constexpr Vector2 ShownInputPosition{ 0, 10 };
    static constexpr Vector2 HiddenListPosition{ 0, 0 };
    static constexpr Vector2 ShownListPosition{ 0, 20 };

    Component& focus_to_restore_;


public:
    CommandInput* input = nullptr;
    CommandList* list = nullptr;


    explicit CommandPalette(Component& focus_to_restore) noexcept;


protected:
    void initialize() noexcept override;

    void on_show() noexcept override;
    void on_hide() noexcept override;

    Component* focus_after_hide() noexcept override { return &focus_to_restore_; }


private:
    void register_default_commands() noexcept;
};




}
