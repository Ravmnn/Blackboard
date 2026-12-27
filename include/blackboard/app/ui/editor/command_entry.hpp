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
    Action action_;


public:
    CommandEntry(std::string name, Action action, const ui::TextStyle& text_style,
        const ui::ButtonStateStyle& button_style) noexcept;


    [[nodiscard]] bool matches(std::string_view query) const noexcept;
    void execute() noexcept;


protected:
    void on_click(const MouseButtonEvent& /*unused*/) noexcept override { execute(); }
};




}
