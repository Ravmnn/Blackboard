#include <blackboard/app/ui/editor/color_menu_button.hpp>




using bb::editor::ColorMenuButton;




ColorMenuButton::ColorMenuButton(const Color& color) noexcept
    : Button({}, DefaultSize, {
        .normal = {
            .radius = DefaultRadius,
            .color = color,
            .outline_thickness = DefaultOutlineThickness,
            .outline_color = DefaultOutlineColor
        }
    })
{
    clip = false;

    relative_position.speed = size.speed = SpringSpeed;
    relative_position.damping = size.damping = SpringDamping;

    this->color.speed = ColorInterpolationSpeed;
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