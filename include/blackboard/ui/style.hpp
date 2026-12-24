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


struct TextStyle
{
    Font font = {}; // Empty uses raylib's default font. A custom font is borrowed.
    float font_size = 20;
    Color color = WHITE;
    RoundedRectangleStyle selection{.radius = 2, .color = {48, 106, 190, 255}};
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
    TextStyle text;
};




}
