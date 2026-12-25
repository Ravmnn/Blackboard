#pragma once

#include <blackboard/ui/components/text.hpp>




namespace bb::ui
{




class TextLink : public Text
{
private:
    TextLinkStateStyle state_style_;


public:
    TextLink(const Vector2& position, std::string text, bool selectable = false, const TextLinkStateStyle& style = {}) noexcept;
    TextLink(const Vector2& position, std::string text, bool selectable = false, const TextStyle& style = {}) noexcept;


    [[nodiscard]] bool can_receive_input() const noexcept override;


protected:
    void update_self() noexcept override;

    virtual void on_click(const MouseButtonEvent& /* unused */) noexcept {}
};




}
