#pragma once

#include <blackboard/ui/components/frame.hpp>
#include <blackboard/ui/components/line_text_input.hpp>




namespace bb::ui
{




class LineTextInputFrame : public Frame<LineTextInput>
{
public:
    LineTextInputFrame() noexcept : LineTextInputFrame(std::string{ }) {}

    explicit LineTextInputFrame(std::convertible_to<std::string> auto&& placeholder, const LineTextInputStateStyle& style = {}) :
        LineTextInputFrame({ }, { }, std::forward<decltype(placeholder)>(placeholder), style)
    {
        layout.emplace();
    }

    LineTextInputFrame(Vector2 position, Vector2 size, std::string placeholder = {}, const LineTextInputStateStyle& style = {}) noexcept;


protected:
    void update_self() noexcept override;
    void update_inactive() noexcept override;
};




}
