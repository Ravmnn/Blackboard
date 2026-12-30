#include <blackboard/ui/components/texture.hpp>




using bb::ui::TextureComponent;




TextureComponent::TextureComponent(const Texture& texture) noexcept :
    TextureComponent({ }, { }, texture)
{
    layout.emplace();
}


TextureComponent::TextureComponent(const Vector2& position, const Vector2& size, const Texture& texture) noexcept :
    Component(position),

    texture_(texture),
    size(size)
{}




void TextureComponent::set_texture(const Texture& texture) noexcept
{
    if (texture_.id == texture.id)
        return;

    UnloadTexture(texture_);
    texture_ = texture;
}


void TextureComponent::draw_self() noexcept
{
    if (!texture_.id)
        return;

    begin_stencil();
    const Rectangle source{0, 0, (float)texture_.width, (float)texture_.height};
    DrawTexturePro(texture_, source, absolute_bounding_box(), {}, 0, modulate_alpha(tint, effective_opacity()));
    end_stencil();
}
