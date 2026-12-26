#include <blackboard/ui/components/text_link.hpp>

#include <utility>

#include <blackboard/ui/context.hpp>




using bb::ui::TextLink;




TextLink::TextLink(const Vector2& position, std::string text, bool selectable, const TextStyle& style) noexcept
    : TextLink(position, std::move(text), selectable, TextLinkStateStyle{ .normal = style })
{
}


TextLink::TextLink(const Vector2& position, std::string text, bool selectable, const TextLinkStateStyle& style) noexcept
    : Text(position, std::move(text), selectable, style.normal), state_style(style)
{
    auto& button = add_mouse_button_event(MOUSE_BUTTON_LEFT, mouse_position_provider, this);
    button.click.subscribe([this](const auto& event) { on_click(event); }, "text_link.click_callback");
}




bool TextLink::can_receive_input() const noexcept
{
    return visible && Clickable::can_receive_input();
}


void TextLink::update_self() noexcept
{
    Text::update_self();

    const TextStyle* style = &state_style.normal;

    if ((!accepts_interaction() || !can_receive_input()) && state_style.disabled)
        style = &*state_style.disabled;

    else if (captures_button(MOUSE_BUTTON_LEFT) && IsMouseButtonDown(MOUSE_BUTTON_LEFT) && state_style.pressed)
        style = &*state_style.pressed;

    else if (is_hover() && state_style.hovered)
        style = &*state_style.hovered;

    else if (is_focused() && state_style.focused)
        style = &*state_style.focused;

    variable_font = style->variable_font;
    font_size = style->font_size;
    color = style->color;
}
