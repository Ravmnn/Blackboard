#include <blackboard/ui/components/text_link.hpp>

#include <utility>

#include <blackboard/ui/context.hpp>




using bb::ui::TextLink;




TextLink::TextLink(const Context& context, const Vector2& position, std::string text) noexcept
    : TextLink(context.style.text, position, std::move(text))
{
}


TextLink::TextLink(const TextStyle& style, const Vector2& position, std::string text) noexcept
    : Text(style, position, std::move(text))
{
    auto& button = add_mouse_button_event(MOUSE_BUTTON_LEFT, mouse_position_provider, this);
    button.click.subscribe([this](const auto& event) { on_click(event); });
}




bool TextLink::can_receive_input() const noexcept
{
    return visible && Clickable::can_receive_input();
}
