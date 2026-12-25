#pragma once

#include <blackboard/ui/components/text.hpp>




namespace bb::ui
{




class TextLink : public Text
{
public:
    TextLink(const Context& context, const Vector2& position, std::string text) noexcept;
    TextLink(const TextStyle& style, const Vector2& position, std::string text) noexcept;


    [[nodiscard]] bool can_receive_input() const noexcept override;


protected:
    virtual void on_click(const MouseButtonEvent& /* unused */) noexcept {}
};




}
