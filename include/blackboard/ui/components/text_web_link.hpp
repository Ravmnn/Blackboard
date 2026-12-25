#pragma once

#include <blackboard/ui/components/text_link.hpp>




namespace bb::ui
{




class TextWebLink : public TextLink
{
public:
    std::string url;


    TextWebLink(const Context& context, const Vector2& position, std::string text, std::string url = {}) noexcept;
    TextWebLink(const TextStyle& style, const Vector2& position, std::string text, std::string url = {}) noexcept;


protected:
    void on_click(const MouseButtonEvent& button) noexcept override;
};




}
