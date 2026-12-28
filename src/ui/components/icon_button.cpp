#include <blackboard/ui/components/icon_button.hpp>

#include <memory>
#include <utility>




using bb::ui::IconButton;




IconButton::IconButton(const std::filesystem::path& stem) :
    IconButton({ }, DefaultSize, stem)
{ }


IconButton::IconButton(const Vector2& position, const Vector2& size, const std::filesystem::path& stem,
    const ButtonStateStyle& button_style) :
    IconButton(position, size, std::make_unique<Icon>(stem), button_style)
{ }


IconButton::IconButton(Texture texture) :
    IconButton({ }, DefaultSize, texture)
{ }


IconButton::IconButton(const Vector2& position, const Vector2& size, Texture texture,
    const ButtonStateStyle& button_style) :
    IconButton(position, size, std::make_unique<Icon>(texture), button_style)
{ }


IconButton::IconButton(std::unique_ptr<Icon> content) :
    IconButton({ }, DefaultSize, std::move(content))
{ }


IconButton::IconButton(const Vector2& position, const Vector2& size, std::unique_ptr<Icon> content,
    const ButtonStateStyle& button_style) :
    Button(position, size, button_style),
    icon((Icon&)add_child(content ? std::move(content) : std::make_unique<Icon>(Texture{ })))
{
    if (!icon.layout)
        icon.layout = LayoutSpec::centered();
}
