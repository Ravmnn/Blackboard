#include <blackboard/ui/components/text_web_link.hpp>

#include <utility>

#include <blackboard/ui/context.hpp>




using bb::ui::TextWebLink;




TextWebLink::TextWebLink(const Vector2& position, std::string text, std::string url, bool selectable, const TextLinkStateStyle& style) noexcept
    : TextLink(position, std::move(text), selectable, style), url(std::move(url))
{
}


TextWebLink::TextWebLink(const Vector2& position, std::string text, std::string url, bool selectable, const TextStyle& style) noexcept
    : TextLink(position, std::move(text), selectable, style), url(std::move(url))
{
}




void TextWebLink::on_click(const MouseButtonEvent& /* unused */) noexcept
{
    if (!url.empty())
        OpenURL(url.c_str());
}
