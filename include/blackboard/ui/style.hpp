#pragma once

#include <optional>

#include <raylib.h>

#include <blackboard/animation/spring.hpp>
#include <blackboard/animation/interpolation.hpp>




namespace bb::ui
{




struct AnimationStyle
{
    float spring_speed = 20.0f;
    float spring_damping = 0.5f;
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




struct ComponentStyle
{
    float self_opacity = 1;
    float opacity = 1;
    float self_scale = 1;
    float scale = 1;
};




struct RoundedRectangleStyle
{
    ComponentStyle component;
    float radius = 0;
    Color color = WHITE;
    float outline_thickness = 0;
    Color outline_color = WHITE;
};




class VariableFont;


struct TextStyle
{
    ComponentStyle component;
    float font_size = 20;
    Color color = WHITE;
    RoundedRectangleStyle selection{.radius = 2, .color = {48, 106, 190, 255}};
    const VariableFont* variable_font = nullptr; // Borrowed; null uses raylib's default.
};


struct IconStyle
{
    ComponentStyle component;
    Color tint = WHITE;
};




struct ButtonStyle
{
    RoundedRectangleStyle background;
    TextStyle label{ .color = BLACK };
    IconStyle icon;
};


struct ButtonStateStyle
{
    ButtonStyle normal;
    // An unset state leaves the current animation targets unchanged.
    std::optional<ButtonStyle> hovered;
    std::optional<ButtonStyle> pressed;
    std::optional<ButtonStyle> focused;
    std::optional<ButtonStyle> disabled;
};




struct ToggleButtonStateStyle
{
    ButtonStateStyle toggled;
    ButtonStateStyle untoggled;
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
    std::optional<TextStyle> placeholder; // Defaults to the input text style at half opacity.
};


struct LineTextInputStateStyle
{
    LineTextInputStyle normal;
    std::optional<LineTextInputStyle> hovered;
    std::optional<LineTextInputStyle> pressed;
    std::optional<LineTextInputStyle> focused;
    std::optional<LineTextInputStyle> disabled;
};




struct ScrollStyle
{
    float thickness = 12;
    float min_thumb_length = 24;
    RoundedRectangleStyle bar{ .radius = 6, .color = { 128, 128, 128, 48 } };
    ButtonStateStyle thumb{
        .normal = { .background = { .radius = 6, .color = { 128, 128, 128, 180 } } },
        .hovered = ButtonStyle{ .background = { .radius = 6, .color = { 110, 110, 110, 220 } } },
        .pressed = ButtonStyle{ .background = { .radius = 6, .color = { 90, 90, 90, 255 } } }
    };
};




struct Style
{
    AnimationStyle animation;
    AnimationStyle layout_animation;

    RoundedRectangleStyle panel;

    IconStyle icon;

    ButtonStateStyle button{
        .hovered = ButtonStyle{ .background = { .color = { 235, 235, 235, 255 } } },
        .pressed = ButtonStyle{ .background = { .color = { 210, 210, 210, 255 } } },
        .focused = ButtonStyle{ .background = { .outline_thickness = 1, .outline_color = GRAY } },
        .disabled = ButtonStyle{ .background = { .color = LIGHTGRAY } }
    };

    ToggleButtonStateStyle toggle_button{
        .toggled = {
            .normal = { .background = { .color = { 172, 207, 247, 255 } } },
            .hovered = ButtonStyle{ .background = { .color = { 196, 221, 250, 255 } } },
            .pressed = ButtonStyle{ .background = { .color = { 143, 188, 241, 255 } } },
            .focused = ButtonStyle{ .background = { .color = { 172, 207, 247, 255 }, .outline_thickness = 1, .outline_color = DARKBLUE } },
            .disabled = ButtonStyle{ .background = { .color = { 183, 194, 207, 255 } } }
        },
        .untoggled = button
    };

    TextStyle text;
    TextLinkStateStyle text_link;
    TextLinkStateStyle text_web_link;

    LineTextInputStateStyle line_text_input;
    ScrollStyle scroll;


    template <typename StyleType, typename Update>
    static constexpr StyleType override(StyleType style, Update&& update)
    {
        if constexpr (requires { style.normal; style.hovered; style.pressed; style.focused; style.disabled; })
            for_each_state(style, update);
        else
            update(style);

        return style;
    }


    template <typename StateStyle, typename Update>
    static constexpr void for_each_state(StateStyle& states, Update&& update)
    {
        update(states.normal);
        // Leave unset states unset so components keep their existing fallback behavior.
        for (auto* state : { &states.hovered, &states.pressed, &states.focused, &states.disabled })
            if (*state)
                update(**state);
    }


    template <typename StateStyle>
    static constexpr void set_all_states(StateStyle& states, decltype(StateStyle::normal) style)
    {
        states.normal = style;
        states.hovered = style;
        states.pressed = style;
        states.focused = style;
        states.disabled = style;
    }
};




}
