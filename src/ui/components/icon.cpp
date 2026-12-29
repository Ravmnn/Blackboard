#include <blackboard/ui/components/icon.hpp>

#include <blackboard/ui/resource_loader.hpp>




using bb::ui::Icon, bb::ui::ResourceLoader;




Icon::Icon(const std::filesystem::path& stem, const IconStyle& style) :
    Icon({ }, DefaultSize, stem, style)
{
    layout = LayoutSpec::centered();
}


Icon::Icon(const Vector2& position, const Vector2& size, const std::filesystem::path& stem, const IconStyle& style) :
    TextureComponent(position, size, { })
{
    set_style(style);
    set_icon(stem);
}


Icon::Icon(Texture texture, const IconStyle& style) noexcept :
    Icon({ }, DefaultSize, texture, style)
{
    layout = LayoutSpec::centered();
}


Icon::Icon(const Vector2& position, const Vector2& size, Texture texture, const IconStyle& style) noexcept :
    TextureComponent(position, size, texture)
{
    set_style(style);
}


bool Icon::set_icon(const std::filesystem::path& stem)
{
    const auto loaded_texture = ResourceLoader::load_icon(stem);
    if (!loaded_texture.id)
        return false;

    SetTextureFilter(loaded_texture, TEXTURE_FILTER_BILINEAR);
    set_texture(loaded_texture);
    return true;
}
