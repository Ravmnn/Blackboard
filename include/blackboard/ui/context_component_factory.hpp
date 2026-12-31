#pragma once

#include <concepts>
#include <memory>
#include <string>
#include <utility>

#include <blackboard/ui/components/button.hpp>
#include <blackboard/ui/components/icon_frame.hpp>
#include <blackboard/ui/components/layout_frame.hpp>
#include <blackboard/ui/components/line_text_input_frame.hpp>
#include <blackboard/ui/components/radial_layout.hpp>
#include <blackboard/ui/components/scroll_frame.hpp>
#include <blackboard/ui/components/text_frame.hpp>
#include <blackboard/ui/components/text_link_frame.hpp>
#include <blackboard/ui/components/text_web_link_frame.hpp>
#include <blackboard/ui/components/texture.hpp>
#include <blackboard/ui/components/toggle_button.hpp>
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




    template <typename T = Scroll, typename... Args>
        requires std::derived_from<T, Scroll> && std::constructible_from<T, Args..., const ScrollStyle&>
    [[nodiscard]] std::unique_ptr<T> create_scroll(Args&&... args) const noexcept
    {
        auto scroll = create<T>(std::forward<Args>(args)..., theme().scroll);
        initialize_scroll_animation(*scroll);
        return scroll;
    }

    template <typename T = Scroll>
        requires std::same_as<T, Scroll>
    [[nodiscard]] std::unique_ptr<T> create_scroll() const noexcept
    {
        return create_scroll<T>(ScrollBars::Vertical);
    }

    template <typename T = Scroll>
        requires std::same_as<T, Scroll>
    [[nodiscard]] std::unique_ptr<T> create_scroll(Vector2 position, Vector2 size) const noexcept
    {
        return create_scroll<T>(position, size, ScrollBars::Vertical);
    }

    [[nodiscard]] std::unique_ptr<Scroll> create_scroll(Vector2 position, Vector2 size, ScrollBars bars) const noexcept
    {
        return create_scroll<Scroll>(position, size, bars);
    }




    template <typename T = ScrollFrame, typename... Args>
        requires std::derived_from<T, ScrollFrame> &&
            std::constructible_from<T, Args..., const ScrollStyle&, const RoundedRectangleStyle&>
    [[nodiscard]] std::unique_ptr<T> create_scroll_frame(Args&&... args) const noexcept
    {
        auto frame = create_rounded_rectangle<T>(std::forward<Args>(args)..., theme().scroll, theme().panel);
        initialize_component_animation(frame->content);
        initialize_scroll_animation(frame->content);
        return frame;
    }

    template <typename T = ScrollFrame>
        requires std::same_as<T, ScrollFrame>
    [[nodiscard]] std::unique_ptr<T> create_scroll_frame() const noexcept
    {
        return create_scroll_frame<T>(ScrollBars::Vertical);
    }

    template <typename T = ScrollFrame>
        requires std::same_as<T, ScrollFrame>
    [[nodiscard]] std::unique_ptr<T> create_scroll_frame(Vector2 position, Vector2 size) const noexcept
    {
        return create_scroll_frame<T>(position, size, ScrollBars::Vertical);
    }

    [[nodiscard]] std::unique_ptr<ScrollFrame> create_scroll_frame(Vector2 position, Vector2 size, ScrollBars bars) const noexcept
    {
        return create_scroll_frame<ScrollFrame>(position, size, bars);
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




    template <typename T = Icon, typename... Args>
        requires std::derived_from<T, Icon> && std::constructible_from<T, Args..., const IconStyle&>
    [[nodiscard]] std::unique_ptr<T> create_icon(Args&&... args) const
    {
        return create<T>(std::forward<Args>(args)..., theme().icon);
    }




    template <typename T = IconFrame, typename... Args>
        requires std::derived_from<T, IconFrame> &&
            std::constructible_from<T, Args..., const IconStyle&, const RoundedRectangleStyle&>
    [[nodiscard]] std::unique_ptr<T> create_icon_frame(Args&&... args) const
    {
        auto frame = std::make_unique<T>(std::forward<Args>(args)..., theme().icon, theme().panel);
        initialize_rounded_rectangle_animation(*frame);
        initialize_component_animation(frame->content);
        return frame;
    }

    [[nodiscard]] std::unique_ptr<IconFrame> create_icon_frame(Vector2 position, Vector2 size, const std::filesystem::path& stem) const
    {
        return create_icon_frame<IconFrame>(position, size, stem);
    }

    [[nodiscard]] std::unique_ptr<IconFrame> create_icon_frame(Vector2 position, Vector2 size, Texture texture) const
    {
        return create_icon_frame<IconFrame>(position, size, texture);
    }




    [[nodiscard]] std::unique_ptr<WindowBackground> create_window_background(Color color) const noexcept
    {
        return create<WindowBackground>(color);
    }




    template <typename T = LayoutFrame, typename... Args>
        requires std::derived_from<T, LayoutFrame> && std::constructible_from<T, Args..., const RoundedRectangleStyle&>
    [[nodiscard]] std::unique_ptr<T> create_layout_frame(Args&&... args) const noexcept
    {
        auto frame = create_rounded_rectangle<T>(std::forward<Args>(args)..., theme().panel);
        initialize_component_animation(frame->content);
        return frame;
    }

    template <typename T = LayoutFrame>
        requires std::same_as<T, LayoutFrame>
    [[nodiscard]] std::unique_ptr<T> create_layout_frame(Layout::Direction direction) const noexcept
    {
        return create_layout_frame<T>(direction, Layout::Metrics{});
    }




    template <typename T = Button, typename... Args>
        requires std::derived_from<T, Button> && std::constructible_from<T, Args..., const ButtonStateStyle&>
    [[nodiscard]] std::unique_ptr<T> create_button(Args&&... args) const noexcept
    {
        auto button = std::make_unique<T>(std::forward<Args>(args)..., theme().button);
        initialize_button_animation(*button);
        return button;
    }




    template <typename T = ToggleButton, typename... Args>
        requires std::derived_from<T, ToggleButton> && std::constructible_from<T, Args..., const ToggleButtonStateStyle&>
    [[nodiscard]] std::unique_ptr<T> create_toggle_button(Args&&... args) const noexcept
    {
        auto button = std::make_unique<T>(std::forward<Args>(args)..., theme().toggle_button);
        initialize_button_animation(*button);
        return button;
    }




    template <typename T = Button, typename... Args>
        requires std::derived_from<T, Button> && std::constructible_from<T, Args..., const ButtonStateStyle&>
    [[nodiscard]] std::unique_ptr<T> create_text_button(std::string text, Args&&... args) const noexcept
    {
        auto button = create_button<T>(std::forward<Args>(args)...);
        initialize_text_animation(button->set_text(std::move(text)));
        return button;
    }

    [[nodiscard]] std::unique_ptr<Button> create_text_button(const Vector2& position, const Vector2& size, std::string text) const noexcept
    {
        return create_text_button(std::move(text), position, size);
    }




    template <typename T = Button, typename... Args>
        requires std::derived_from<T, Button> && std::constructible_from<T, Args..., const ButtonStateStyle&>
    [[nodiscard]] std::unique_ptr<T> create_icon_button(const std::filesystem::path& stem, Args&&... args) const
    {
        auto button = create_button<T>(std::forward<Args>(args)...);
        initialize_component_animation(button->set_icon(stem));
        return button;
    }




    template <typename T = ToggleButton, typename... Args>
        requires std::derived_from<T, ToggleButton> && std::constructible_from<T, Args..., const ToggleButtonStateStyle&>
    [[nodiscard]] std::unique_ptr<T> create_text_toggle_button(std::string text, Args&&... args) const noexcept
    {
        auto button = create_toggle_button<T>(std::forward<Args>(args)...);
        initialize_text_animation(button->set_text(std::move(text)));
        return button;
    }

    template <typename T = ToggleButton, typename... Args>
        requires std::derived_from<T, ToggleButton> && std::constructible_from<T, Args..., const ToggleButtonStateStyle&>
    [[nodiscard]] std::unique_ptr<T> create_text_toggle_button(std::string untoggled, std::string toggled, Args&&... args) const noexcept
    {
        auto button = create_text_toggle_button<T>(std::move(untoggled), std::forward<Args>(args)...);
        initialize_text_animation(button->set_toggled_text(std::move(toggled)));
        return button;
    }

    [[nodiscard]] std::unique_ptr<ToggleButton> create_text_toggle_button(const Vector2& position, const Vector2& size,
        std::string text) const noexcept
    {
        return create_text_toggle_button(std::move(text), position, size);
    }

    [[nodiscard]] std::unique_ptr<ToggleButton> create_text_toggle_button(const Vector2& position, const Vector2& size,
        std::string untoggled, std::string toggled) const noexcept
    {
        return create_text_toggle_button(std::move(untoggled), std::move(toggled), position, size);
    }




    template <typename T = ToggleButton, typename... Args>
        requires std::derived_from<T, ToggleButton> && std::constructible_from<T, Args..., const ToggleButtonStateStyle&>
    [[nodiscard]] std::unique_ptr<T> create_icon_toggle_button(const std::filesystem::path& stem, Args&&... args) const
    {
        auto button = create_toggle_button<T>(std::forward<Args>(args)...);
        initialize_component_animation(button->set_icon(stem));
        return button;
    }

    template <typename T = ToggleButton, typename... Args>
        requires std::derived_from<T, ToggleButton> && std::constructible_from<T, Args..., const ToggleButtonStateStyle&>
    [[nodiscard]] std::unique_ptr<T> create_icon_toggle_button(const std::filesystem::path& untoggled,
        const std::filesystem::path& toggled, Args&&... args) const
    {
        auto button = create_icon_toggle_button<T>(untoggled, std::forward<Args>(args)...);
        initialize_component_animation(button->set_toggled_icon(toggled));
        return button;
    }

    [[nodiscard]] std::unique_ptr<ToggleButton> create_icon_toggle_button(const Vector2& position, const Vector2& size,
        const std::filesystem::path& stem) const
    {
        return create_icon_toggle_button(stem, position, size);
    }

    [[nodiscard]] std::unique_ptr<ToggleButton> create_icon_toggle_button(const Vector2& position, const Vector2& size,
        const std::filesystem::path& untoggled, const std::filesystem::path& toggled) const
    {
        return create_icon_toggle_button(untoggled, toggled, position, size);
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
        return create<T>(std::forward<Args>(args)..., theme().line_text_input);
    }

    template <typename T = LineTextInput>
        requires std::same_as<T, LineTextInput>
    [[nodiscard]] std::unique_ptr<T> create_line_text_input(Vector2 position, Vector2 size) const noexcept
    {
        return create_line_text_input<T>(position, size, std::string{});
    }




    template <typename T = LineTextInputFrame, typename... Args>
        requires std::derived_from<T, LineTextInputFrame> && std::constructible_from<T, Args..., const LineTextInputStateStyle&>
    [[nodiscard]] std::unique_ptr<T> create_line_text_input_frame(Args&&... args) const noexcept
    {
        auto frame = create_rounded_rectangle<T>(std::forward<Args>(args)..., theme().line_text_input);
        initialize_component_animation(frame->content);
        return frame;
    }

    [[nodiscard]] std::unique_ptr<LineTextInputFrame> create_line_text_input_frame(Vector2 position, Vector2 size) const noexcept
    {
        return create_line_text_input_frame(position, size, std::string{});
    }




    [[nodiscard]] std::unique_ptr<TextFrame> create_text_frame(Vector2 position, Vector2 size, std::string text, bool selectable = false) const noexcept
    {
        auto frame = create_rounded_rectangle<TextFrame>(position, size, std::move(text), selectable, theme().text, theme().panel);
        initialize_text_animation(frame->content);
        return frame;
    }




    [[nodiscard]] std::unique_ptr<TextLinkFrame> create_text_link_frame(Vector2 position, Vector2 size, std::string text, bool selectable = false) const noexcept
    {
        auto frame = create_rounded_rectangle<TextLinkFrame>(position, size, std::move(text), selectable, theme().text_link, theme().panel);
        initialize_text_animation(frame->content);
        return frame;
    }




    [[nodiscard]] std::unique_ptr<TextWebLinkFrame> create_text_web_link_frame(Vector2 position, Vector2 size, std::string text,
        std::string url = {}, bool selectable = false) const noexcept
    {
        auto frame = create_rounded_rectangle<TextWebLinkFrame>(position, size, std::move(text), std::move(url), selectable, theme().text_web_link, theme().panel);
        initialize_text_animation(frame->content);
        return frame;
    }




private:
    [[nodiscard]] const Style& theme() const noexcept;


    void initialize_component_animation(Component& component) const noexcept;
    void initialize_radial_layout_animation(RadialLayout& layout) const noexcept;
    void initialize_scroll_animation(Scroll& scroll) const noexcept;
    void initialize_shape_animation(Shape& shape) const noexcept;
    void initialize_rounded_rectangle_animation(RoundedRectangle& rectangle) const noexcept;
    void initialize_button_animation(Button& button) const noexcept;
    void initialize_text_animation(Text& text) const noexcept;
};




}
