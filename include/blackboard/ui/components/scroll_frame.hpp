#pragma once

#include <blackboard/ui/components/frame.hpp>
#include <blackboard/ui/components/scroll.hpp>




namespace bb::ui
{




class ScrollFrame : public Frame<Scroll>
{
public:
    explicit ScrollFrame(ScrollBars bars = ScrollBars::Vertical, const ScrollStyle& style = { },
        const RoundedRectangleStyle& frame_style = { }) noexcept;
    ScrollFrame(Vector2 position, Vector2 size, ScrollBars bars = ScrollBars::Vertical,
        const ScrollStyle& style = { }, const RoundedRectangleStyle& frame_style = { }) noexcept;
};




}
