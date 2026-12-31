#include <blackboard/app/ui/editor/color_menu_button.hpp>




using bb::editor::ColorMenuButton;




ColorMenuButton::ColorMenuButton(const Color& color, const ui::ButtonStateStyle& /* unused */) noexcept
    : Button({ }, DefaultSize, {})
{
    ui::Style::set_all_states(state_style, ui::ButtonStyle{
        .background = {
            .radius = DefaultSize.x / 2,
            .color = color,
            .outline_thickness = 2,
            .outline_color = { 50, 50, 50, 255 }
        }
    });

    state_style.hovered->background.component.scale = 1.3;
    state_style.hovered->background.outline_thickness = 1;

    state_style.pressed->background.component.scale = 1.2;

    clip = false;

    size.speed = SpringSpeed;
    size.damping = SpringDamping;
}




void ColorMenuButton::set_opacity(const uint8_t opacity) noexcept
{
    Shape::set_opacity(opacity);
    color.current.a = outline_color.current.a = opacity;
}
