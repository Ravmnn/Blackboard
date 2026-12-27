#pragma once

#include <blackboard/ui/components/line_text_input_frame.hpp>




namespace bb::editor
{




class CommandInput : public ui::LineTextInputFrame
{
private:
    static constexpr Vector2 Size{ 420, 40 };


public:
    explicit CommandInput(const ui::LineTextInputStateStyle& style = {}) noexcept;
};




}
