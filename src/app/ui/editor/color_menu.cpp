#include <blackboard/app/ui/editor/color_menu.hpp>

#include <blackboard/ui/context.hpp>
#include <blackboard/ui/style.hpp>
#include <blackboard/app/ui/editor/color_menu_button.hpp>




using
bb::ui::Clickable,
bb::ui::Button,
bb::editor::ColorMenu;




ColorMenu::ColorMenu(Component& focus_to_restore) noexcept :
    RadialLayout({}, 0), focus_to_restore_(focus_to_restore)
{
    clip = false;
    visible = false;
    relative_position.immediate = true;

    radius.set_value_immediately(HiddenRadius);
    radius.speed = ui::AnimationStyle{}.interpolation_speed;
    set_children_opacity(HiddenOpacity);


    color_selected.subscribe([this](const Color& color) { on_color_selected(color); });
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
    set_children_opacity(ShownOpacity);
    set_children_ignore_input(false);

    visible = true;
    is_shown_ = true;

    if (context)
        context->set_focus_to(this);
}


void ColorMenu::hide() noexcept
{
    radius = HiddenRadius;
    set_children_opacity(HiddenOpacity);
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
    add_child(std::make_unique<ColorMenuButton>(color));
}




void ColorMenu::update_self() noexcept
{
    RadialLayout::update_self();

    if (!is_shown_)
        return;

    if (context)
    {
        auto* focus = context->component_with_focus();
        if (focus && (focus == this || focus->is_child_of(*this)))
        {
            if (context->has_keyboard_focus(*focus) && IsKeyPressed(KEY_ESCAPE))
            {
                hide();
                return;
            }
        }
        else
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

    if (auto* button = dynamic_cast<Button*>(&child); button && button->is_hover())
        position *= 1.1;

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