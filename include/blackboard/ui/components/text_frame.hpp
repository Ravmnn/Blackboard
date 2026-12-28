#pragma once

#include <blackboard/ui/components/frame.hpp>
#include <blackboard/ui/components/text.hpp>




namespace bb::ui
{




class TextFrame : public Frame<Text>
{
public:
    explicit TextFrame(std::convertible_to<std::string> auto&& text, bool selectable = false,
        const TextStyle& style = {}, const RoundedRectangleStyle& frame_style = {}) :
        TextFrame({ }, { }, std::forward<decltype(text)>(text), selectable, style, frame_style)
    {
        layout.emplace();
    }


    TextFrame(Vector2 position, Vector2 size, std::string text, bool selectable = false,
        const TextStyle& style = {}, const RoundedRectangleStyle& frame_style = {}) noexcept;
};




}
