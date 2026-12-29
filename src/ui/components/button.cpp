#include <blackboard/ui/components/button.hpp>

#include <utility>

#include <blackboard/math/collisions.hpp>
#include <blackboard/ui/components/icon.hpp>
#include <blackboard/ui/components/text.hpp>
#include <blackboard/ui/context.hpp>




using bb::ui::Button;




Button::Button(const ButtonStateStyle& style) noexcept :
    Button({ }, { }, style)
{
    layout.emplace();
}


Button::Button(const Vector2& position, const Vector2& size, const ButtonStateStyle& style) noexcept :
    RoundedRectangle(position, size, style.normal.background),
    Clickable(MousePositionProvider::screen()),
    state_style(style)
{
    add_mouse_button_event(MainButtonId, mouse_position_provider, this);

    main_button().down.subscribe([this](const auto& button) { on_down(button); }, "button.down_callback");
    main_button().press.subscribe([this](const auto& button) { on_press(button); }, "button.press_callback");
    main_button().release.subscribe([this](const auto& button) { on_release(button); }, "button.release_callback");
    main_button().click.subscribe([this](const auto& button) { on_click(button); }, "button.click_callback");
    main_button().drag_start.subscribe([this](const auto& button) { on_drag_start(button); }, "button.drag_start_callback");
    main_button().drag_end.subscribe([this](const auto& button) { on_drag_end(button); }, "button.drag_end_callback");
}




Button::Button(const Vector2& position, const Vector2& size, const ButtonStateStyle& style, Label label) noexcept :
    Button(position, size, style)
{
    set_text(std::move(label.text));
}


Button::Button(const Vector2& position, const Vector2& size, const ButtonStateStyle& style, const IconSource& icon) :
    Button(position, size, style)
{
    set_icon(icon.stem);
}




void Button::set_content(std::unique_ptr<Component> content) noexcept
{
    replace_content(content_, std::move(content), style_for(state_style));
}


void Button::replace_content(Component*& slot, std::unique_ptr<Component> content, const ButtonStyle& style) noexcept
{
    if (slot)
        remove_required_child(*slot);

    slot = nullptr;
    if (content)
    {
        if (!content->layout)
            content->layout = LayoutSpec::centered();

        slot = &add_required_child(std::move(content));
        apply_content_style(*slot, style);
    }

    if (context)
        context->request_layout_refresh();
}


bb::ui::Text* Button::text_content() noexcept
{
    return dynamic_cast<Text*>(content());
}


const bb::ui::Text* Button::text_content() const noexcept
{
    return dynamic_cast<const Text*>(content());
}


bb::ui::Icon* Button::icon_content() noexcept
{
    return dynamic_cast<Icon*>(content());
}


const bb::ui::Icon* Button::icon_content() const noexcept
{
    return dynamic_cast<const Icon*>(content());
}


bb::ui::Text& Button::set_text(std::string text) noexcept
{
    auto label = std::make_unique<Text>(Vector2{ }, std::move(text));
    auto& result = *label;
    set_content(std::move(label));
    return result;
}


bb::ui::Icon& Button::set_icon(const std::filesystem::path& stem)
{
    auto icon = std::make_unique<Icon>(stem);
    auto& result = *icon;
    set_content(std::move(icon));
    return result;
}




bool Button::is_point_over(const Vector2& point) const noexcept
{
    return math::Collisions::point_inside_rounded_rectangle(point, absolute_bounding_box(), corner_radius());
}




void Button::update() noexcept
{
    if (!accepts_interaction())
    {
        if (visible)
            update_inactive();

        return;
    }

    RoundedRectangle::update();
}


void Button::update_self() noexcept
{
    Clickable::update();

    if (!accepts_interaction() || !can_receive_input())
        update_state_style(&ButtonStateStyle::disabled);

    else if (captures_button(MainButtonId) && main_button().is_button_down())
        update_state_style(&ButtonStateStyle::pressed);

    else if (is_hover())
        update_state_style(&ButtonStateStyle::hovered);

    else if (is_focused())
        update_state_style(&ButtonStateStyle::focused);

    else
        update_state_style(nullptr);
}


void Button::update_inactive() noexcept
{
    if (update_state_style(&ButtonStateStyle::disabled))
        update_geometry();
}


bool Button::update_state_style(const StateStyle state) noexcept
{
    const auto* optional_style = state ? &(state_style.*state) : nullptr;
    const bool has_style = !optional_style || optional_style->has_value();
    if (state == current_style)
        return has_style;

    current_style = state;
    if (!has_style)
        return false;

    set_style(optional_style ? **optional_style : state_style.normal);
    return true;
}


const bb::ui::ButtonStyle& Button::style_for(const ButtonStateStyle& states) const noexcept
{
    return current_style && (states.*current_style) ? *(states.*current_style) : states.normal;
}


void Button::set_style(const ButtonStyle& style) noexcept
{
    RoundedRectangle::set_style(style.background);
    if (auto* child = content())
        apply_content_style(*child, style);
}


void Button::apply_content_style(Component& content, const ButtonStyle& style) noexcept
{
    if (auto* label = content.as<Text>())
        label->set_style(style.label);
    else if (auto* icon = content.as<Icon>())
        icon->set_style(style.icon);
}




void Button::on_press(const MouseButtonEvent& /* unused */) noexcept
{
    if (context)
        context->set_focus_to(this);
}
