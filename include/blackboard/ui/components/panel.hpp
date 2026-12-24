#pragma once

#include <blackboard/rendering/effects/rounded_rectangle.hpp>
#include <blackboard/ui/components/layout.hpp>




namespace bb::ui
{




class Panel : public Layout
{
private:
    rendering::RoundedRectangleEffect effect_;


public:
    float radius = 0;
    Color color = WHITE;
    float outline_thickness = 0;
    Color outline_color = WHITE;


    using Layout::Layout;


private:
    void draw_self() noexcept override;
};




}
