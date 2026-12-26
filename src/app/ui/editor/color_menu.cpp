#include <blackboard/app/ui/editor/color_menu.hpp>

#include <cmath>

#include <blackboard/ui/context.hpp>
#include <blackboard/ui/style.hpp>
#include <blackboard/app/ui/editor/color_menu_button.hpp>




using
bb::ui::Button,
bb::editor::ColorMenu;




ColorMenu::ColorMenu(Component& focus_to_restore) noexcept :
    RadialLayout({}, HiddenRadius),
    focus_to_restore_(focus_to_restore),
    opacity_(HiddenOpacity, OpacityInterpolationSpeed)
{
    clip = false;
    visible = false;


    keybindings.block_parent_scopes = true;
    keybindings.bind("blackboard.editor.color_menu.close", { KEY_ESCAPE }, [this] { hide(); });

    color_selected.subscribe([this](const Color& color) { on_color_selected(color); }, "blackboard.editor.color_menu.color_selected_callback");
}


void ColorMenu::initialize() noexcept
{
    ui::RadialLayout::initialize();

    relative_position.immediate = true;
}




void ColorMenu::toggle(const Vector2& position) noexcept
{
    if (!is_shown_)
        show(position);
    else
        hide();
}


void ColorMenu::show(const Vector2& position) noexcept
{
    if (is_shown_)
        return;

    set_absolute_position(position);

    radius = ShownRadius;
    opacity_ = ShownOpacity;
    set_children_ignore_input(false);

    visible = true;
    is_shown_ = true;

    if (context)
        context->set_focus_to(this);
}


void ColorMenu::hide() noexcept
{
    radius = HiddenRadius;
    opacity_ = HiddenOpacity;
    set_children_ignore_input(true);

    is_shown_ = false;

    auto* focus = context ? context->component_with_focus() : nullptr;
    if (focus && (focus == this || focus->is_child_of(*this)))
        context->set_focus_to(&focus_to_restore_);
    else
        unfocus();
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
    button->ignore_input = !is_shown_;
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
    if (!is_shown_)
    {
        if (radius.current == HiddenRadius && opacity_.current == HiddenOpacity)
            visible = false;

        return;
    }

    if (context)
    {
        auto* focus = context->component_with_focus();
        if (!focus || (focus != this && !focus->is_child_of(*this)))
        {
            hide();
            return;
        }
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




void ColorMenu::on_unfocus() noexcept
{
    auto* focus = context ? context->component_with_focus() : nullptr;
    if (!is_shown_ || (focus && focus->is_child_of(*this)))
        return;

    hide();
}
