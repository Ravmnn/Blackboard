#include <blackboard/app/ui/editor/color_menu.hpp>

#include <cmath>

#include <blackboard/app/ui/editor/color_menu_button.hpp>




using
bb::ui::Button,
bb::editor::ColorMenu;




ColorMenu::ColorMenu(Component& focus_to_restore) noexcept :
    Popup(Vector2{}, HiddenRadius),
    focus_to_restore_(focus_to_restore),
    opacity_(HiddenOpacity, OpacityInterpolationSpeed)
{
    clip = false;
    keybindings.block_parent_scopes = true;

    color_selected.subscribe([this](const Color& color) { on_color_selected(color); }, "blackboard.editor.color_menu.color_selected_callback");
}


void ColorMenu::initialize() noexcept
{
    ui::RadialLayout::initialize();

    relative_position.immediate = true;
}




void ColorMenu::on_show() noexcept
{
    radius = ShownRadius;
    opacity_ = ShownOpacity;
    set_children_ignore_input(false);
}


void ColorMenu::on_hide() noexcept
{
    radius = HiddenRadius;
    opacity_ = HiddenOpacity;
    set_children_ignore_input(true);
}




void ColorMenu::add_colors(const std::initializer_list<Color>& colors) noexcept
{
    for (const auto& color : colors)
        add_color(color);
}


void ColorMenu::add_color(const Color& color) noexcept
{
    auto button = std::make_unique<ColorMenuButton>(color);
    button->set_opacity((uint8_t)std::round(opacity_.current));
    button->ignore_input = !is_shown();
    add_child(std::move(button));
}




void ColorMenu::update_geometry() noexcept
{
    RadialLayout::update_geometry();

    opacity_.update(); // Interpolate in float so small steps aren't lost to rounding every frame.
    const auto opacity = (uint8_t)std::round(opacity_.current);
    for_each_children<ColorMenuButton>([opacity](ColorMenuButton* button) { button->set_opacity(opacity); });
}


void ColorMenu::update_self() noexcept
{
    Popup::update_self();

    if (!is_shown())
    {
        if (radius.current == HiddenRadius && opacity_.current == HiddenOpacity)
            visible = false;

        return;
    }

    for_each_children<Button>([this](Button* const child) {
        if (!child->is_clicked())
            return;

        color_selected.trigger(ColorAlpha(child->color, 255));
    });
}




Vector2 ColorMenu::get_position_for_child(Component& child, const size_t index, size_t count) noexcept
{
    Vector2 position = RadialLayout::get_position_for_child(child, index, count);

    if (const auto* button = dynamic_cast<ColorMenuButton*>(&child))
        position *= button->radial_scale();

    return position;
}




void ColorMenu::on_color_selected(const Color& /*unused*/) noexcept
{
    hide();
}




void ColorMenu::set_children_ignore_input(const bool ignore) noexcept
{
    for_each_children<Button>([ignore](Button* const child) { child->ignore_input = ignore; });
}
