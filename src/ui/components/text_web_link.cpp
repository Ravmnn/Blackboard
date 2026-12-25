#include <blackboard/ui/components/text_web_link.hpp>

#include <utility>

#include <blackboard/ui/context.hpp>




using bb::ui::TextWebLink;




TextWebLink::TextWebLink(const Context& context, const Vector2& position, std::string text, std::string url) noexcept
    : TextWebLink(context.style.text, position, std::move(text), std::move(url))
{
}


TextWebLink::TextWebLink(const TextStyle& style, const Vector2& position, std::string text, std::string url) noexcept
    : TextLink(style, position, std::move(text)), url(std::move(url))
{
}




void TextWebLink::on_click(const MouseButtonEvent& /* unused */) noexcept
{
    if (!url.empty())
        OpenURL(url.c_str());
}
