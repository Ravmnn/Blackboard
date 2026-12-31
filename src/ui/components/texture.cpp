#include <blackboard/ui/components/texture.hpp>

#include <blackboard/rendering/stencil.hpp>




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


void TextureComponent::begin_stencil() noexcept
{
    Component::begin_stencil();
    if (!clip || !texture_.id || children().empty() || self_scale.current == 1)
        return;

    // The texture normally writes its own mask. Keep the original quad for the children.
    rendering::Stencil::disable_color();
    DrawRectangleRec(absolute_bounding_box(), WHITE);
    rendering::Stencil::enable_color();
    rendering::Stencil::begin_write(GL_LEQUAL, stencil_id(), GL_KEEP);
}


void TextureComponent::draw_self() noexcept
{
    if (!texture_.id)
        return;

    const Rectangle source{0, 0, (float)texture_.width, (float)texture_.height};
    DrawTexturePro(texture_, source, absolute_bounding_box(), {}, 0, modulate_alpha(tint, effective_opacity()));
}
