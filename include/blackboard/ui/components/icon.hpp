#pragma once

#include <filesystem>

#include <blackboard/ui/components/texture.hpp>
#include <blackboard/ui/style.hpp>




namespace bb::ui
{




// TODO: create IconFrame : Frame<Icon>
// TODO: create ScrollFrame : Frame<Scroll>
class Icon : public TextureComponent
{
public:
    static constexpr Vector2 DefaultSize{ 24, 24 };


    explicit Icon(const std::filesystem::path& stem, const IconStyle& style = { });
    Icon(const Vector2& position, const Vector2& size, const std::filesystem::path& stem, const IconStyle& style = { });

    // Takes ownership of the texture.
    explicit Icon(Texture texture, const IconStyle& style = { }) noexcept;
    Icon(const Vector2& position, const Vector2& size, Texture texture, const IconStyle& style = { }) noexcept;


    void set_style(const IconStyle& style) noexcept
    {
        Component::set_style(style.component);
        tint = style.tint;
    }

    void set_color(Color color) noexcept { tint = color; }
    void set_size(const Vector2& display_size) noexcept { size = display_size; }

    // Takes ownership without changing the icon's display size or color.
    using TextureComponent::set_texture;

    // Keeps the current texture if loading fails.
    bool set_icon(const std::filesystem::path& stem);
};




}
