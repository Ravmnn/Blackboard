#pragma once

#include <blackboard/ui/components/frame.hpp>
#include <blackboard/ui/components/text_link.hpp>




namespace bb::ui
{




class TextLinkFrame : public Frame<TextLink>
{
public:
    TextLinkFrame(Vector2 position, Vector2 size, std::string text, bool selectable = false,
        const TextLinkStateStyle& style = {}, const RoundedRectangleStyle& frame_style = {}) noexcept;
};




}
