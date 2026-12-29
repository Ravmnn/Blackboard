#include <blackboard/app/ui/editor/color_menu_button.hpp>

#include <cmath>



using bb::editor::ColorMenuButton;




ColorMenuButton::ColorMenuButton(const Color& color) noexcept
    : Button({ }, DefaultSize, {
        .normal = { .background = {
            .radius = DefaultRadius,
            .color = color,
            .outline_thickness = DefaultOutlineThickness,
            .outline_color = DefaultOutlineColor
        } }
    })
{
    clip = false;

    size.speed = SpringSpeed;
    size.damping = SpringDamping;
}




void ColorMenuButton::set_opacity(const uint8_t opacity) noexcept
{
    Shape::set_opacity(opacity);
    color.current.a = outline_color.current.a = opacity;
}


float ColorMenuButton::radial_scale() const noexcept
{
    const float expansion = (size.current.x - DefaultSize.x) / (DefaultHoveredSize.x - DefaultSize.x);
    return std::lerp(1.0f, 1.1f, expansion);
}




void ColorMenuButton::on_entered() noexcept
{
    Button::on_entered();

    size = DefaultHoveredSize;
}


void ColorMenuButton::on_leaved() noexcept
{
    Button::on_leaved();

    size = DefaultSize;
}
