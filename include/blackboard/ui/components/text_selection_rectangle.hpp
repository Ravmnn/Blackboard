#pragma once

#include <blackboard/ui/components/rounded_rectangle.hpp>




namespace bb::ui
{




class TextSelectionRectangle
{
private:
    friend class ContextComponentFactory;

    RoundedRectangle rectangle_;


public:
    RoundedRectangleStyle style;


    explicit TextSelectionRectangle(const RoundedRectangleStyle& style) noexcept : rectangle_({}, {}, style), style(style) {}
    virtual ~TextSelectionRectangle() = default;


    virtual void update() noexcept;
    virtual void draw(Rectangle bounds) noexcept; // Called behind the glyphs, once per selected visual line.
};




}
