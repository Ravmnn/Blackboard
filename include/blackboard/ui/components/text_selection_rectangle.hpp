#pragma once

#include <blackboard/ui/components/rectangle_painter.hpp>




namespace bb::ui
{




class TextSelectionRectangle
{
private:
    RectanglePainter painter_;


public:
    RoundedRectangleStyle style;


    explicit TextSelectionRectangle(const RoundedRectangleStyle& style) noexcept : style(style) {}
    virtual ~TextSelectionRectangle() = default;


    virtual void update() noexcept {}
    virtual void draw(Rectangle bounds, float opacity = 1) noexcept; // Called behind the glyphs, once per selected visual line.
};




}
