#pragma once

#include <blackboard/ui/components/frame.hpp>
#include <blackboard/ui/components/text_web_link.hpp>




namespace bb::ui
{




class TextWebLinkFrame : public Frame<TextWebLink>
{
public:
    explicit TextWebLinkFrame(std::convertible_to<std::string> auto&& text, std::string url = {}, bool selectable = false,
        const TextLinkStateStyle& style = {}, const RoundedRectangleStyle& frame_style = {}) :
        TextWebLinkFrame({ }, { }, std::forward<decltype(text)>(text), std::move(url), selectable, style, frame_style)
    {
        layout.emplace();
    }


    TextWebLinkFrame(Vector2 position, Vector2 size, std::string text, std::string url = {}, bool selectable = false,
        const TextLinkStateStyle& style = {}, const RoundedRectangleStyle& frame_style = {}) noexcept;
};




}
