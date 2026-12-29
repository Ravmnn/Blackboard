#pragma once

#include <filesystem>
#include <string>
#include <utility>

#include <blackboard/ui/clickable.hpp>
#include <blackboard/ui/focusable.hpp>
#include <blackboard/ui/components/rounded_rectangle.hpp>
#include <blackboard/ui/style.hpp>




namespace bb::ui
{

class Icon;
class Text;



class Button : public RoundedRectangle, public Clickable, public Focusable
{
private:
    Component* content_ = nullptr;


public:
    static constexpr int MainButtonId = MOUSE_BUTTON_LEFT;


    using StateStyle = std::optional<ButtonStyle> ButtonStateStyle::*;

    struct Label
    {
        std::string text;
    };

    struct IconSource
    {
        std::filesystem::path stem;
    };

    ButtonStateStyle state_style;
    StateStyle current_style = nullptr; // Null identifies the normal state.


    explicit Button(const ButtonStateStyle& style = {}) noexcept;
    template <typename Content>
        requires std::same_as<Content, Label> || std::same_as<Content, IconSource>
    Button(Content content, const ButtonStateStyle& style = { }) noexcept(std::same_as<Content, Label>) :
        Button({ }, { }, style, std::move(content))
    {
        layout.emplace();
    }

    Button(const Vector2& position, const Vector2& size, const ButtonStateStyle& style = {}) noexcept;
    Button(const Vector2& position, const Vector2& size, const ButtonStateStyle& style, Label label) noexcept;
    Button(const Vector2& position, const Vector2& size, const ButtonStateStyle& style, const IconSource& icon);


    // Replaces only the content slot. Null clears it; content without layout is centered.
    virtual void set_content(std::unique_ptr<Component> content) noexcept;
    [[nodiscard]] virtual Component* content() noexcept { return content_; }
    [[nodiscard]] virtual const Component* content() const noexcept { return content_; }

    [[nodiscard]] Text* text_content() noexcept;
    [[nodiscard]] const Text* text_content() const noexcept;
    [[nodiscard]] Icon* icon_content() noexcept;
    [[nodiscard]] const Icon* icon_content() const noexcept;

    Text& set_text(std::string text) noexcept;
    Icon& set_icon(const std::filesystem::path& stem);


    using RoundedRectangle::set_style;
    void set_style(const ButtonStyle& style) noexcept;


    void update() noexcept override;


    MouseButtonEvent& main_button() noexcept { return (*this)[MainButtonId]; }


    [[nodiscard]] bool is_point_over(const Vector2& point) const noexcept override;

    [[nodiscard]] bool can_receive_input() const noexcept override { return Clickable::can_receive_input() && visible; }


protected:
    [[nodiscard]] const ButtonStyle& style_for(const ButtonStateStyle& states) const noexcept;
    void replace_content(Component*& slot, std::unique_ptr<Component> content, const ButtonStyle& style) noexcept;


    void update_self() noexcept override;
    virtual bool update_state_style(StateStyle state) noexcept;


    void on_entered() noexcept override {}
    void on_leaved() noexcept override {}

    virtual void on_down(const MouseButtonEvent& /* unused */) noexcept {}
    virtual void on_press(const MouseButtonEvent& /* unused */) noexcept;
    virtual void on_release(const MouseButtonEvent& /* unused */) noexcept {}
    virtual void on_click(const MouseButtonEvent& /* unused */) noexcept {}
    virtual void on_drag_start(const MouseButtonEvent& /* unused */) noexcept {}
    virtual void on_drag_end(const MouseButtonEvent& /* unused */) noexcept {}


private:
    static void apply_content_style(Component& content, const ButtonStyle& style) noexcept;
    void update_inactive() noexcept override;
};




}
