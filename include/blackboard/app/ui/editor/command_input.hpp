#pragma once

#include <blackboard/ui/components/line_text_input_frame.hpp>




namespace bb::editor
{




class CommandInput : public ui::LineTextInputFrame
{
public:
    explicit CommandInput(const ui::LineTextInputStateStyle& style = {}) noexcept;
};




}
