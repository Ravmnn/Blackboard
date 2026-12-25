#pragma once

#include <optional>

#include <raylib.h>

#include <blackboard/animation/spring.hpp>
#include <blackboard/animation/interpolation.hpp>




namespace bb::ui
{




struct AnimationStyle
{
    float spring_speed = 12.0f;
    float spring_damping = 0.6f;
    float interpolation_speed = 5.0f;


    template <typename T>
    animation::Spring<T> create_spring(const T& current) const noexcept
    {
        return animation::Spring<T>(current, spring_damping, spring_speed);
    }


    template <typename T>
    animation::ExponentialInterpolation<T> create_exponential_interpolation(const T& current) const noexcept
    {
        return animation::ExponentialInterpolation<T>(current, interpolation_speed);
    }
};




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
    std::optional<RoundedRectangleStyle> normal; // TODO: this one should not be optional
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


struct TextLinkStateStyle
{
    TextStyle normal;
    std::optional<TextStyle> hovered;
    std::optional<TextStyle> pressed;
    std::optional<TextStyle> focused;
    std::optional<TextStyle> disabled;
};




struct LineTextInputStyle
{
    RoundedRectangleStyle background{ .color = BLANK };
    TextStyle text;
};


struct LineTextInputStateStyle
{
    LineTextInputStyle normal;
    std::optional<LineTextInputStyle> hovered;
    std::optional<LineTextInputStyle> pressed;
    std::optional<LineTextInputStyle> focused;
    std::optional<LineTextInputStyle> disabled;
};




struct Style
{
    AnimationStyle animation;

    RoundedRectangleStyle panel;

    ButtonStateStyle button{
        .hovered = RoundedRectangleStyle{.color = {235, 235, 235, 255}},
        .pressed = RoundedRectangleStyle{.color = {210, 210, 210, 255}},
        .focused = RoundedRectangleStyle{.outline_thickness = 1, .outline_color = GRAY},
        .disabled = RoundedRectangleStyle{.color = LIGHTGRAY}
    };

    TextStyle text;
    TextLinkStateStyle text_link;
    TextLinkStateStyle text_web_link;

    LineTextInputStateStyle line_text_input;
};




}
