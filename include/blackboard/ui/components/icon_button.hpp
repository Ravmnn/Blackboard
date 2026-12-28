#pragma once

#include <memory>

#include <blackboard/ui/components/button.hpp>
#include <blackboard/ui/components/icon.hpp>




namespace bb::ui
{




class IconButton : public Button
{
private:
    [[nodiscard]] bool can_remove_child(const Component& child) const noexcept override { return &child != &icon; }


public:
    static constexpr Vector2 DefaultSize{ 32, 32 };


    Icon& icon; // Owned by the tree for the lifetime of the button.


    explicit IconButton(const std::filesystem::path& stem);
    IconButton(const Vector2& position, const Vector2& size, const std::filesystem::path& stem,
        const ButtonStateStyle& button_style = { });

    // Takes ownership of the texture or icon. A null icon creates an empty child.
    explicit IconButton(Texture texture);
    IconButton(const Vector2& position, const Vector2& size, Texture texture,
        const ButtonStateStyle& button_style = { });

    explicit IconButton(std::unique_ptr<Icon> content);
    IconButton(const Vector2& position, const Vector2& size, std::unique_ptr<Icon> content,
        const ButtonStateStyle& button_style = { });
};




}
