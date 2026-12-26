#pragma once

#include <blackboard/ui/components/layout_frame.hpp>
#include <blackboard/ui/components/line_text_input_frame.hpp>




namespace bb::editor
{




class CommandInput : public ui::LineTextInputFrame
{
private:
    static constexpr Vector2 Size{ 420, 40 };

    [[nodiscard]] static ui::LineTextInputStateStyle pill_style(ui::LineTextInputStateStyle style) noexcept;


public:
    explicit CommandInput(const ui::LineTextInputStateStyle& style = {}) noexcept;
};




class CommandList : public ui::LayoutFrame
{
public:
    explicit CommandList(const ui::RoundedRectangleStyle& style = {}) noexcept;
};




class CommandPalette : public ui::Layout
{
public:
    explicit CommandPalette() noexcept;


protected:
    void initialize() noexcept override;
};




}
