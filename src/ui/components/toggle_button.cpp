#include <blackboard/ui/components/toggle_button.hpp>

#include <blackboard/ui/components/icon.hpp>
#include <blackboard/ui/components/text.hpp>
#include <blackboard/ui/context.hpp>




using bb::ui::ToggleButton;




ToggleButton::ToggleButton(const ToggleButtonStateStyle& style) noexcept :
    ToggleButton({ }, { }, style)
{
    layout.emplace();
}


ToggleButton::ToggleButton(const Vector2& position, const Vector2& size, const ToggleButtonStateStyle& style) noexcept
    : Button(position, size, style.untoggled), toggle_state_style(style)
{}




void ToggleButton::set_content(std::unique_ptr<Component> content) noexcept
{
    Button::set_content(std::move(content));
    update_content();
}


void ToggleButton::set_toggled_content(std::unique_ptr<Component> content) noexcept
{
    if (!content && !toggled_content_)
        return;

    replace_content(toggled_content_, std::move(content), style_for(toggle_state_style.toggled));
    if (!toggled_content_ && Button::content())
        Button::content()->visible = true;

    update_content();
}


bb::ui::Text& ToggleButton::set_toggled_text(std::string text) noexcept
{
    auto label = std::make_unique<Text>(Vector2{ }, std::move(text));
    auto& result = *label;
    set_toggled_content(std::move(label));
    return result;
}


bb::ui::Icon& ToggleButton::set_toggled_icon(const std::filesystem::path& stem)
{
    auto icon = std::make_unique<Icon>(stem);
    auto& result = *icon;
    set_toggled_content(std::move(icon));
    return result;
}


bb::ui::Component* ToggleButton::content() noexcept
{
    return is_toggled() && toggled_content_ ? toggled_content_ : Button::content();
}


const bb::ui::Component* ToggleButton::content() const noexcept
{
    return is_toggled() && toggled_content_ ? toggled_content_ : Button::content();
}




void ToggleButton::update_content() noexcept
{
    if (toggled_content_)
    {
        if (auto* untoggled = Button::content())
            untoggled->visible = !is_toggled();
        toggled_content_->visible = is_toggled();

        if (context)
            context->request_layout_refresh();
    }

    update_state_style(current_style);
}


void ToggleButton::on_toggled() noexcept
{
    update_content();
}


void ToggleButton::on_untoggled() noexcept
{
    update_content();
}




bool ToggleButton::update_state_style(const StateStyle state) noexcept
{
    current_style = state;
    const auto& style = is_toggled() ? toggle_state_style.toggled : toggle_state_style.untoggled;

    // Missing interaction styles fall back to this palette, not the previous one.
    set_style(style_for(style));

    return true;
}


void ToggleButton::on_click(const MouseButtonEvent& button) noexcept
{
    Button::on_click(button);
    toggle();
}
