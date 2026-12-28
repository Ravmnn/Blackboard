#pragma once

#include <blackboard/ui/components/text.hpp>




namespace bb::ui
{




class TextLink : public Text
{
public:
    TextLinkStateStyle state_style;


    explicit TextLink(std::convertible_to<std::string> auto&& text, bool selectable = false, const TextLinkStateStyle& style = {}) :
        TextLink(Vector2{ }, std::forward<decltype(text)>(text), selectable, style)
    {
        layout.emplace();
    }

    TextLink(std::convertible_to<std::string> auto&& text, bool selectable, const TextStyle& style) :
        TextLink(std::forward<decltype(text)>(text), selectable, TextLinkStateStyle{ .normal = style })
    { }


    TextLink(const Vector2& position, std::string text, bool selectable = false, const TextLinkStateStyle& style = {}) noexcept;
    TextLink(const Vector2& position, std::string text, bool selectable = false, const TextStyle& style = {}) noexcept;


    [[nodiscard]] bool can_receive_input() const noexcept override;


protected:
    void update_self() noexcept override;

    virtual void on_click(const MouseButtonEvent& /* unused */) noexcept {}
};




}
