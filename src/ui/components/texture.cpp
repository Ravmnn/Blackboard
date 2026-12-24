#include <blackboard/ui/components/texture.hpp>




using bb::ui::TextureComponent;




TextureComponent::TextureComponent(const Vector2& position, const Vector2& size, const Texture& texture) noexcept :
    Component(position),

    texture_(texture),
    size(size)
{}




void TextureComponent::draw_self() noexcept
{
    begin_stencil();
    const Rectangle source{0, 0, (float)texture_.width, (float)texture_.height};
    DrawTexturePro(texture_, source, absolute_bounding_box(), {}, 0, tint);
    end_stencil();
}
