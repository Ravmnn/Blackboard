#pragma once

#include <optional>

#include <blackboard/rendering/effects/rounded_rectangle.hpp>
#include <blackboard/ui/style.hpp>




namespace bb::ui
{




class RectanglePainter
{
private:
    std::optional<rendering::RoundedRectangleEffect> effect_;


public:
    void draw(Rectangle bounds, const RoundedRectangleStyle& style) noexcept;
};




}
