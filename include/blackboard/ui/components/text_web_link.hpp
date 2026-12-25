#pragma once

#include <blackboard/ui/components/text_link.hpp>




namespace bb::ui
{




class TextWebLink : public TextLink
{
public:
    std::string url;


    TextWebLink(const Vector2& position, std::string text, std::string url = {}, bool selectable = false, const TextLinkStateStyle& style = {}) noexcept;
    TextWebLink(const Vector2& position, std::string text, std::string url = {}, bool selectable = false, const TextStyle& style = {}) noexcept;


protected:
    void on_click(const MouseButtonEvent& button) noexcept override;
};




}
