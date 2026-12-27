#pragma once

#include <blackboard/ui/style.hpp>




namespace bb::app
{




struct DefaultUiStyle
{
    [[nodiscard]] static constexpr ui::Style make(const ui::VariableFont* variable_font) noexcept
    {
        constexpr Color surface{ 35, 41, 50, 255 };
        constexpr Color field{ 26, 31, 39, 255 };
        constexpr Color raised{ 46, 54, 66, 255 };
        constexpr Color hovered{ 55, 65, 80, 255 };
        constexpr Color pressed{ 40, 49, 62, 255 };
        constexpr Color border{ 77, 89, 106, 255 };
        constexpr Color foreground{ 210, 216, 244, 255 };
        constexpr Color muted{ 143, 155, 172, 255 };
        constexpr Color accent{ 143, 188, 241, 255 };
        constexpr Color accent_hovered{ 181, 211, 250, 255 };
        constexpr Color accent_pressed{ 116, 161, 220, 255 };


        const auto rectangle = [](Color fill, Color outline) constexpr
        {
            return ui::RoundedRectangleStyle{ .radius = 10, .color = fill, .outline_thickness = 1, .outline_color = outline };
        };

        const auto text = [variable_font](Color color)
        {
            return ui::TextStyle{
                .color = color,
                .selection = { .radius = 2, .color = { 54, 83, 121, 255 } },
                .variable_font = variable_font
            };
        };


        return {
            .animation = {
                .spring_speed = 24,
                .spring_damping = 0.55
            },

            .layout_animation = {
                .spring_speed = 24,
                .spring_damping = 0.7
            },


            .panel = rectangle(surface, border),


            .button = {
                .normal = rectangle(raised, border),
                .hovered = rectangle(hovered, border),
                .pressed = rectangle(pressed, accent_pressed),
                .focused = rectangle(raised, accent),
                .disabled = rectangle(surface, raised)
            },


            .text = text(foreground),

            .text_link = {
                .normal = text(foreground),
                .hovered = text(accent_hovered),
                .pressed = text(accent_pressed),
                .focused = text(accent),
                .disabled = text(muted)
            },

            .text_web_link = {
                .normal = text(accent),
                .hovered = text(accent_hovered),
                .pressed = text(accent_pressed),
                .focused = text(accent_hovered),
                .disabled = text(muted)
            },


            .line_text_input = {
                .normal = ui::LineTextInputStyle{ rectangle(field, border), text(foreground) },
                .hovered = ui::LineTextInputStyle{ rectangle(surface, border), text(foreground) },
                .pressed = ui::LineTextInputStyle{ rectangle(pressed, accent_pressed), text(foreground) },
                .focused = ui::LineTextInputStyle{ rectangle(field, accent), text(foreground) },
                .disabled = ui::LineTextInputStyle{ rectangle(surface, raised), text(muted) }
            },

            .button_text = text(foreground)
        };
    }
};




}
