#pragma once

#include <blackboard/ui/components/button.hpp>
#include <blackboard/ui/toggleable.hpp>




namespace bb::ui
{




class ToggleButton : public Button, public Toggleable
{
private:
    Component* toggled_content_ = nullptr;


    void update_content() noexcept;


public:
    ToggleButtonStateStyle toggle_state_style{ .toggled = state_style, .untoggled = state_style };


    using Button::Button;
    using Toggleable::toggle; // Keep toggle state separate from Focusable::toggle().


    explicit ToggleButton(const ToggleButtonStateStyle& style) noexcept;
    ToggleButton(const Vector2& position, const Vector2& size, const ToggleButtonStateStyle& style) noexcept;

    template <typename Off, typename On>
        requires (std::same_as<Off, Label> || std::same_as<Off, IconSource>)
            && (std::same_as<On, Label> || std::same_as<On, IconSource>)
    ToggleButton(Off untoggled, On toggled, const ToggleButtonStateStyle& style = { }) :
        Button(std::move(untoggled), style.untoggled), toggle_state_style(style)
    {
        if constexpr (std::same_as<On, Label>)
            set_toggled_text(std::move(toggled.text));
        else
            set_toggled_icon(toggled.stem);
    }


    // The default content serves both states until a toggled alternative is set.
    void set_content(std::unique_ptr<Component> content) noexcept override;
    void set_toggled_content(std::unique_ptr<Component> content) noexcept;
    Text& set_toggled_text(std::string text) noexcept;
    Icon& set_toggled_icon(const std::filesystem::path& stem);

    [[nodiscard]] Component* toggled_content() noexcept { return toggled_content_; }
    [[nodiscard]] const Component* toggled_content() const noexcept { return toggled_content_; }

    [[nodiscard]] Component* content() noexcept override;
    [[nodiscard]] const Component* content() const noexcept override;


protected:
    void on_toggled() noexcept override;
    void on_untoggled() noexcept override;
    bool update_state_style(StateStyle state) noexcept override;
    void on_click(const MouseButtonEvent& button) noexcept override;
};




}
