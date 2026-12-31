#pragma once

#include <blackboard/ui/draggable.hpp>
#include <blackboard/ui/components/button.hpp>
#include <blackboard/ui/components/layout.hpp>




namespace bb::ui
{




enum class ScrollBars : std::uint8_t { Vertical = 1, Horizontal = 2, Both = 3 };


[[nodiscard]] constexpr ScrollBars operator|(ScrollBars left, ScrollBars right) noexcept
{
    return (ScrollBars)((unsigned)left | (unsigned)right);
}




class Scroll;
class ScrollBar;


class ScrollThumb : public Button, public Draggable
{
private:
    ScrollBar& bar_;


public:
    ScrollThumb(ScrollBar& bar, const ButtonStateStyle& style) noexcept;


private:
    void update_self() noexcept override;
    void on_press(const MouseButtonEvent&) noexcept override {} // Preserve focus in the content.
    [[nodiscard]] Vector2 drag_position() const noexcept override { return top_left_absolute_position(); }
    void on_drag(Vector2 position) noexcept override;
};




class ScrollBar : public RoundedRectangle, public Clickable
{
private:
    friend class ScrollThumb;

    Scroll& scroll_;
    bool vertical_;
    float travel_ = 0;


public:
    ScrollThumb& thumb;


    ScrollBar(Scroll& scroll, bool vertical, const ScrollStyle& style) noexcept;


    void update() noexcept override { Component::update(); }
    [[nodiscard]] bool is_point_over(const Vector2& point) const noexcept override;


private:
    [[nodiscard]] float axis(Vector2 value) const noexcept { return vertical_ ? value.y : value.x; }
    void move_thumb(Vector2 position) noexcept;
    void arrange() noexcept override;
    void update_self() noexcept override;
};




class Scroll : public Component, public Clickable
{
private:
    class Viewport;

    Vector2 size_;
    Vector2 offset_ = { };
    Vector2 max_offset_ = { };
    mutable Vector2 measured_content_limit_ = { };
    Component& viewport_;
    ScrollBar* vertical_ = nullptr;
    ScrollBar* horizontal_ = nullptr;


public:
    Layout& content;

    float wheel_step = 40; // Content pixels per wheel unit.
    float tolerance = 0; // Overflow in pixels allowed on each axis before its scrollbar appears.
    float thickness;
    float min_thumb_length;


    explicit Scroll(ScrollBars bars = ScrollBars::Vertical, const ScrollStyle& style = { }) noexcept;
    Scroll(Vector2 position, Vector2 size, ScrollBars bars = ScrollBars::Vertical, const ScrollStyle& style = { }) noexcept;


    using Component::add_child;
    Component& add_child(std::unique_ptr<Component> child) noexcept override;
    [[nodiscard]] Component& viewport() noexcept { return viewport_; }
    [[nodiscard]] ScrollBar* vertical_bar() const noexcept { return vertical_; }
    [[nodiscard]] ScrollBar* horizontal_bar() const noexcept { return horizontal_; }
    [[nodiscard]] Vector2 offset() const noexcept { return offset_; }
    [[nodiscard]] Vector2 max_offset() const noexcept { return max_offset_; }
    void scroll_to(Vector2 offset) noexcept;


    void update() noexcept override { Component::update(); }
    [[nodiscard]] bool is_point_over(const Vector2& point) const noexcept override;


private:
    [[nodiscard]] Vector2 gutters(Vector2 room, Vector2 extent) const noexcept;
    [[nodiscard]] Vector2 content_measure_limit(Vector2 room) const noexcept;
    [[nodiscard]] Vector2 intrinsic_size() const noexcept override { return size_; }
    [[nodiscard]] Vector2 child_measure_limit(Vector2 available) const noexcept override;
    [[nodiscard]] Vector2 measure_content(Vector2 available) const noexcept override;
    void arrange() noexcept override;
    bool on_mouse_wheel(Vector2 wheel) noexcept override;
    void update_self() noexcept override { Clickable::update(); }
    void draw_self() noexcept override {}
};




}
