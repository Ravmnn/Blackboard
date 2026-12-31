#pragma once

#include <blackboard/ui/components/component.hpp>




namespace bb::ui
{




// keep the name as it is to avoid conflicts with raylib's Texture class
class TextureComponent : public Component
{
private:
    Texture texture_;


public:
    Color tint = WHITE;
    Vector2 size;


    explicit TextureComponent(const Texture& texture) noexcept;
    TextureComponent(const Vector2& position, const Vector2& size, const Texture& texture) noexcept;
    ~TextureComponent() override { UnloadTexture(texture_); }


    [[nodiscard]] const Texture& texture() const noexcept { return texture_; }


protected:
    // Takes ownership of the new texture, releasing the previous one.
    void set_texture(const Texture& texture) noexcept;


    [[nodiscard]] Vector2 intrinsic_size() const noexcept override { return size; }
    void begin_stencil() noexcept override;
    void draw_self() noexcept override;
};




}
