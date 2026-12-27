#include <blackboard/ui/components/text_button.hpp>

#include <memory>
#include <utility>




using bb::ui::TextButton;




TextButton::TextButton(const Vector2& position, const Vector2& size, std::string text,
    const TextStyle& text_style, const ButtonStateStyle& button_style) noexcept :
    Button(position, size, button_style),
    text((Text&)add_child(std::make_unique<Text>(Vector2{}, std::move(text), false, text_style)))
{
    this->text.layout = LayoutSpec::centered();
}
