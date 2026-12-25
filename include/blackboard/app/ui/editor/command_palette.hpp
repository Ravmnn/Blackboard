#pragma once

#include <blackboard/ui/components/panel.hpp>
#include <blackboard/ui/components/line_text_input.hpp>




namespace bb::editor
{




class CommandInput : public ui::LineTextInput
{
private:
    static constexpr Vector2 Size{ 420, 40 };

    [[nodiscard]] static ui::LineTextInputStateStyle pill_style(const ui::LineTextInputStateStyle& style) noexcept;


public:
    explicit CommandInput() noexcept;
};




class CommandList : public ui::Panel
{
public:
    explicit CommandList() noexcept;
};




class CommandPalette : public ui::Layout
{
public:
    explicit CommandPalette() noexcept;
};




}
