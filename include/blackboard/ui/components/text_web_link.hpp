#pragma once

#include <blackboard/ui/components/text_link.hpp>




namespace bb::ui
{




class TextWebLink : public TextLink
{
public:
    std::string url;


    explicit TextWebLink(std::convertible_to<std::string> auto&& text, std::string url = {}, bool selectable = false,
        const TextLinkStateStyle& style = {}) :
        TextWebLink(Vector2{ }, std::forward<decltype(text)>(text), std::move(url), selectable, style)
    {
        layout.emplace();
    }

    TextWebLink(std::convertible_to<std::string> auto&& text, std::string url, bool selectable, const TextStyle& style) :
        TextWebLink(std::forward<decltype(text)>(text), std::move(url), selectable, TextLinkStateStyle{ .normal = style })
    { }


    TextWebLink(const Vector2& position, std::string text, std::string url = {}, bool selectable = false, const TextLinkStateStyle& style = {}) noexcept;
    TextWebLink(const Vector2& position, std::string text, std::string url = {}, bool selectable = false, const TextStyle& style = {}) noexcept;


protected:
    void on_click(const MouseButtonEvent& button) noexcept override;
};




}
