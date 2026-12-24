#pragma once

#include <optional>

#include <raylib.h>




namespace bb::ui
{




struct RoundedRectangleStyle
{
    float radius = 0;
    Color color = WHITE;
    float outline_thickness = 0;
    Color outline_color = WHITE;
};


struct ButtonStateStyle
{
    // An unset state leaves the current animation targets unchanged.
    std::optional<RoundedRectangleStyle> normal;
    std::optional<RoundedRectangleStyle> hovered;
    std::optional<RoundedRectangleStyle> pressed;
    std::optional<RoundedRectangleStyle> focused;
    std::optional<RoundedRectangleStyle> disabled;
};


struct Style
{
    RoundedRectangleStyle panel;
    ButtonStateStyle button{
        .normal = RoundedRectangleStyle{},
        .hovered = RoundedRectangleStyle{.color = {235, 235, 235, 255}},
        .pressed = RoundedRectangleStyle{.color = {210, 210, 210, 255}},
        .focused = RoundedRectangleStyle{.outline_thickness = 1, .outline_color = GRAY},
        .disabled = RoundedRectangleStyle{.color = LIGHTGRAY}
    };
};




}
