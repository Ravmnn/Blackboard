#pragma once

#include <functional>
#include <string>
#include <string_view>

#include <blackboard/ui/components/button.hpp>




namespace bb::editor
{




class CommandEntry : public ui::Button
{
public:
    using Action = std::function<void()>;


private:
    std::string name_;
    Action action_;


public:
    CommandEntry(std::string name, Action action, const ui::ButtonStateStyle& style = {}) noexcept;


    [[nodiscard]] bool matches(std::string_view query) const noexcept;
    void execute() noexcept;


protected:
    void initialize() noexcept override;
    void on_click(const MouseButtonEvent& /*unused*/) noexcept override { execute(); }
};




}
