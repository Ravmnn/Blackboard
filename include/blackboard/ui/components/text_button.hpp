#pragma once

#include <string>

#include <blackboard/ui/components/button.hpp>
#include <blackboard/ui/components/text.hpp>




namespace bb::ui
{




class TextButton : public Button
{
private:
    [[nodiscard]] bool can_remove_child(const Component& child) const noexcept override { return &child != &text; }


public:
    Text& text; // Owned by the tree for the lifetime of the button.


    TextButton(const Vector2& position, const Vector2& size, std::string text,
        const TextStyle& text_style = { .color = BLACK }, const ButtonStateStyle& button_style = {}) noexcept;
};




}
