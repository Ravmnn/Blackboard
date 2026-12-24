#pragma once

#include <blackboard/ui/style.hpp>




namespace bb::ui
{




class TextSelectionRectangle
{
public:
    RoundedRectangleStyle style;


    explicit TextSelectionRectangle(const RoundedRectangleStyle& style) noexcept : style(style) {}
    virtual ~TextSelectionRectangle() = default;


    virtual void update() noexcept {}
    virtual void draw(Rectangle bounds) noexcept; // Called behind the glyphs, once per selected visual line.
};




}
