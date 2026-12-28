#pragma once

#include <filesystem>

#include <blackboard/ui/components/texture.hpp>




namespace bb::ui
{




class Icon : public TextureComponent
{
public:
    static constexpr Vector2 DefaultSize{ 24, 24 };


    explicit Icon(const std::filesystem::path& stem);
    Icon(const Vector2& position, const Vector2& size, const std::filesystem::path& stem);

    // Takes ownership of the texture.
    explicit Icon(Texture texture) noexcept;
    Icon(const Vector2& position, const Vector2& size, Texture texture) noexcept;


    void set_color(Color color) noexcept { tint = color; }
    void set_size(const Vector2& display_size) noexcept { size = display_size; }

    // Takes ownership without changing the icon's display size or color.
    using TextureComponent::set_texture;

    // Keeps the current texture if loading fails.
    bool set_icon(const std::filesystem::path& stem);
};




}
