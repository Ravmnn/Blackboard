#pragma once

#include <concepts>
#include <memory>
#include <string>
#include <utility>

#include <blackboard/ui/components/button.hpp>
#include <blackboard/ui/components/line_text_input.hpp>
#include <blackboard/ui/components/panel.hpp>
#include <blackboard/ui/components/radial_layout.hpp>
#include <blackboard/ui/components/text_web_link.hpp>
#include <blackboard/ui/components/texture.hpp>
#include <blackboard/ui/components/window_background.hpp>




namespace bb::ui
{




class Context;


class ContextComponentFactory
{
public:
    const Context& context;


    explicit ContextComponentFactory(const Context& context) : context(context) {}




    // The caller owns the created component and decides where to attach it.
    template <typename T, typename... Args>
        requires std::derived_from<T, Component> && std::constructible_from<T, Args...>
    [[nodiscard]] std::unique_ptr<T> create(Args&&... args) const noexcept
    {
        auto component = std::make_unique<T>(std::forward<Args>(args)...);
        initialize_component_animation(*component);
        return component;
    }




    template <typename T = Layout, typename... Args>
        requires std::derived_from<T, Layout> && std::constructible_from<T, Args...>
    [[nodiscard]] std::unique_ptr<T> create_layout(Args&&... args) const noexcept
    {
        return create<T>(std::forward<Args>(args)...);
    }




    template <typename T = RadialLayout, typename... Args>
        requires std::derived_from<T, RadialLayout> && std::constructible_from<T, Args...>
    [[nodiscard]] std::unique_ptr<T> create_radial_layout(Args&&... args) const noexcept
    {
        auto component = std::make_unique<T>(std::forward<Args>(args)...);
        initialize_radial_layout_animation(*component);
        return component;
    }




    template <typename T = Shape, typename... Args>
        requires std::derived_from<T, Shape> && std::constructible_from<T, Args...>
    [[nodiscard]] std::unique_ptr<T> create_shape(Args&&... args) const noexcept
    {
        auto component = std::make_unique<T>(std::forward<Args>(args)...);
        initialize_shape_animation(*component);
        return component;
    }




    template <typename T = TextureComponent, typename... Args>
        requires std::derived_from<T, TextureComponent> && std::constructible_from<T, Args...>
    [[nodiscard]] std::unique_ptr<T> create_texture_component(Args&&... args) const noexcept
    {
        return create<T>(std::forward<Args>(args)...);
    }




    [[nodiscard]] std::unique_ptr<WindowBackground> create_window_background(Color color) const noexcept
    {
        return create<WindowBackground>(color);
    }




    template <typename T = Panel, typename... Args>
        requires std::derived_from<T, Panel> && std::constructible_from<T, Args..., const RoundedRectangleStyle&>
    [[nodiscard]] std::unique_ptr<T> create_panel(Args&&... args) const noexcept
    {
        auto component = std::make_unique<T>(std::forward<Args>(args)..., theme().panel);
        initialize_panel_animation(*component);
        return component;
    }

    template <typename T = Panel>
        requires std::same_as<T, Panel>
    [[nodiscard]] std::unique_ptr<T> create_panel(Layout::Direction direction) const noexcept
    {
        return create_panel<T>(direction, Layout::Metrics{});
    }




    template <typename T = Button, typename... Args>
        requires std::derived_from<T, Button> && std::constructible_from<T, Args..., const ButtonStateStyle&>
    [[nodiscard]] std::unique_ptr<T> create_button(Args&&... args) const noexcept
    {
        auto button = std::make_unique<T>(std::forward<Args>(args)..., theme().button);
        initialize_rounded_rectangle_animation(*button);
        return button;
    }




    template <typename T = RoundedRectangle, typename... Args>
        requires std::derived_from<T, RoundedRectangle> && std::constructible_from<T, Args...>
    [[nodiscard]] std::unique_ptr<T> create_rounded_rectangle(Args&&... args) const noexcept
    {
        auto component = std::make_unique<T>(std::forward<Args>(args)...);
        initialize_rounded_rectangle_animation(*component);
        return component;
    }




    template <typename T = Text, typename... Args>
        requires std::derived_from<T, Text> && std::constructible_from<T, Args..., const TextStyle&>
    [[nodiscard]] std::unique_ptr<T> create_text(Args&&... args) const noexcept
    {
        auto component = std::make_unique<T>(std::forward<Args>(args)..., theme().text);
        initialize_text_animation(*component);
        return component;
    }

    template <typename T = Text>
        requires std::same_as<T, Text>
    [[nodiscard]] std::unique_ptr<T> create_text(const Vector2& position, std::string text) const noexcept
    {
        return create_text<T>(position, std::move(text), false);
    }


    template <typename T = TextLink, typename... Args>
        requires std::derived_from<T, TextLink> && std::constructible_from<T, Args..., const TextLinkStateStyle&>
    [[nodiscard]] std::unique_ptr<T> create_text_link(Args&&... args) const noexcept
    {
        auto component = std::make_unique<T>(std::forward<Args>(args)..., theme().text_link);
        initialize_text_animation(*component);
        return component;
    }

    template <typename T = TextLink>
        requires std::same_as<T, TextLink>
    [[nodiscard]] std::unique_ptr<T> create_text_link(const Vector2& position, std::string text) const noexcept
    {
        return create_text_link<T>(position, std::move(text), false);
    }


    template <typename T = TextWebLink, typename... Args>
        requires std::derived_from<T, TextWebLink> && std::constructible_from<T, Args..., const TextLinkStateStyle&>
    [[nodiscard]] std::unique_ptr<T> create_text_web_link(Args&&... args) const noexcept
    {
        auto component = std::make_unique<T>(std::forward<Args>(args)..., theme().text_web_link);
        initialize_text_animation(*component);
        return component;
    }

    template <typename T = TextWebLink>
        requires std::same_as<T, TextWebLink>
    [[nodiscard]] std::unique_ptr<T> create_text_web_link(const Vector2& position, std::string text, std::string url = {}) const noexcept
    {
        return create_text_web_link<T>(position, std::move(text), std::move(url), false);
    }




    template <typename T = LineTextInput, typename... Args>
        requires std::derived_from<T, LineTextInput> && std::constructible_from<T, Args..., const LineTextInputStateStyle&>
    [[nodiscard]] std::unique_ptr<T> create_line_text_input(Args&&... args) const noexcept
    {
        auto component = std::make_unique<T>(std::forward<Args>(args)..., theme().line_text_input);
        initialize_line_text_input_animation(*component);
        return component;
    }

    template <typename T = LineTextInput>
        requires std::same_as<T, LineTextInput>
    [[nodiscard]] std::unique_ptr<T> create_line_text_input(Vector2 position, Vector2 size) const noexcept
    {
        return create_line_text_input<T>(position, size, std::string{});
    }




private:
    [[nodiscard]] const Style& theme() const noexcept;


    void initialize_component_animation(Component& component) const noexcept;
    void initialize_radial_layout_animation(RadialLayout& layout) const noexcept;
    void initialize_shape_animation(Shape& shape) const noexcept;
    void initialize_rounded_rectangle_animation(RoundedRectangle& rectangle) const noexcept;
    void initialize_panel_animation(Panel& panel) const noexcept;
    void initialize_text_animation(Text& text) const noexcept;
    void initialize_text_selection_animation(Text& text) const noexcept;
    void initialize_line_text_input_animation(LineTextInput& input) const noexcept;
};




}
