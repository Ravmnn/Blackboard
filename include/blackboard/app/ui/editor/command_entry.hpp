#pragma once

#include <functional>
#include <string>
#include <string_view>

#include <blackboard/ui/components/text_button.hpp>




namespace bb::editor
{




class CommandEntry : public ui::TextButton
{
public:
    using Action = std::function<void()>;


private:
    ui::TextStyle text_style_;

    Action action_;
    bool selected_ = false;


public:
    CommandEntry(std::string name, Action action, const ui::TextStyle& text_style,
        const ui::ButtonStateStyle& button_style) noexcept;


    [[nodiscard]] bool matches(std::string_view query) const noexcept;
    [[nodiscard]] bool is_selected() const noexcept { return selected_; }
    void set_selected(bool selected) noexcept { selected_ = selected; }
    void execute() noexcept;


protected:
    void update_self() noexcept override;
    void on_press(const MouseButtonEvent& /*unused*/) noexcept override {} // Keep keyboard focus in the input.
    void on_click(const MouseButtonEvent& /*unused*/) noexcept override { execute(); }
};




}
