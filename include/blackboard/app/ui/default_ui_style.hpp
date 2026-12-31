#pragma once

#include <blackboard/ui/style.hpp>




namespace bb::app
{




struct DefaultUiStyle
{
    static constexpr Color surface{ 35, 41, 50, 255 };
    static constexpr Color field{ 26, 31, 39, 255 };
    static constexpr Color raised{ 46, 54, 66, 255 };
    static constexpr Color hovered{ 55, 65, 80, 255 };
    static constexpr Color pressed{ 40, 49, 62, 255 };
    static constexpr Color border{ 77, 89, 106, 255 };
    static constexpr Color foreground{ 210, 216, 244, 255 };
    static constexpr Color muted{ 143, 155, 172, 255 };
    static constexpr Color accent{ 143, 188, 241, 255 };
    static constexpr Color accent_hovered{ 181, 211, 250, 255 };
    static constexpr Color accent_pressed{ 116, 161, 220, 255 };


    static constexpr auto rectangle = [](Color fill, Color outline) constexpr
    {
        return ui::RoundedRectangleStyle{ .radius = 10, .color = fill, .outline_thickness = 1, .outline_color = outline };
    };

    static constexpr auto text = [](Color color, const ui::VariableFont* variable_font)
    {
        return ui::TextStyle{
            .color = color,
            .selection = { .radius = 2, .color = { 54, 83, 121, 255 } },
            .variable_font = variable_font
        };
    };




    [[nodiscard]] static constexpr ui::Style make(const ui::VariableFont* variable_font) noexcept
    {
        const auto button_style = [variable_font](Color fill, Color outline, Color content = foreground)
        {
            return ui::ButtonStyle{
                .background = rectangle(fill, outline),
                .label = text(content, variable_font),
                .icon = { .tint = content }
            };
        };

        const ui::ButtonStateStyle button{
            .normal = button_style(raised, border),
            .hovered = button_style(hovered, border),
            .pressed = button_style(pressed, accent_pressed),
            .focused = button_style(raised, accent),
            .disabled = button_style(surface, raised, muted)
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
            .icon = { .tint = foreground },


            .button = button,

            .toggle_button = {
                .toggled = {
                    .normal = button_style(pressed, accent_pressed),
                    .hovered = button_style(hovered, accent),
                    .pressed = button_style(field, accent_pressed),
                    .focused = button_style(pressed, accent_hovered),
                    .disabled = button_style(surface, muted, muted)
                },
                .untoggled = button
            },


            .text = text(foreground, variable_font),

            .text_link = {
                .normal = text(foreground, variable_font),
                .hovered = text(accent_hovered, variable_font),
                .pressed = text(accent_pressed, variable_font),
                .focused = text(accent, variable_font),
                .disabled = text(muted, variable_font)
            },

            .text_web_link = {
                .normal = text(accent, variable_font),
                .hovered = text(accent_hovered, variable_font),
                .pressed = text(accent_pressed, variable_font),
                .focused = text(accent_hovered, variable_font),
                .disabled = text(muted, variable_font)
            },


            .line_text_input = {
                .normal = ui::LineTextInputStyle{ rectangle(field, border), text(foreground, variable_font) },
                .hovered = ui::LineTextInputStyle{ rectangle(surface, border), text(foreground, variable_font) },
                .pressed = ui::LineTextInputStyle{ rectangle(pressed, accent_pressed), text(foreground, variable_font) },
                .focused = ui::LineTextInputStyle{ rectangle(field, accent), text(foreground, variable_font) },
                .disabled = ui::LineTextInputStyle{ rectangle(surface, raised), text(muted, variable_font) }
            },

            .scroll = {
                .thickness = 8,
                .bar = { .radius = 4, .color = field },
                .thumb = {
                    .normal = { .background = { .radius = 4, .color = border } },
                    .hovered = ui::ButtonStyle{ .background = { .radius = 4, .color = muted } },
                    .pressed = ui::ButtonStyle{ .background = { .component = { .scale = 0.98 }, .radius = 4, .color = accent_pressed } }
                }
            }
        };
    }
};




}
