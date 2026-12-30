#pragma once

#include <cstdint>
#include <limits>
#include <optional>

#include <raylib.h>

#include <blackboard/animation/spring.hpp>




namespace bb::ui
{




enum class Alignment : std::uint8_t { Start, Center, End };


struct Insets
{
    float left = 0;
    float top = 0;
    float right = 0;
    float bottom = 0;


    [[nodiscard]] static Insets symmetric(float value) noexcept {
        return Insets{ value, value, value, value };
    }

    [[nodiscard]] static Insets symmetric(float vertical, float horizontal) noexcept {
        return Insets{ horizontal, vertical, horizontal, vertical };
    }

    [[nodiscard]] Vector2 extent() const noexcept { return {left + right, top + bottom}; }
    [[nodiscard]] Insets scaled(float scale) const noexcept;
    [[nodiscard]] Rectangle inset(Rectangle box) const noexcept;
};




struct LayoutSize
{
    enum class Policy : std::uint8_t { Content, Fixed, Fill, Percent };


    Policy policy = Policy::Content;
    float value = 0; // Percent uses a fraction: 0.5 is half the available length.
    float min = 0;
    float max = std::numeric_limits<float>::infinity();


    [[nodiscard]] static LayoutSize content() noexcept { return {}; }
    [[nodiscard]] static LayoutSize fixed(float length) noexcept { return {Policy::Fixed, length}; }
    [[nodiscard]] static LayoutSize fill() noexcept { return {Policy::Fill}; }
    [[nodiscard]] static LayoutSize percent(float fraction) noexcept { return {Policy::Percent, fraction}; }


    [[nodiscard]] float clamp(float length) const noexcept;
    [[nodiscard]] float preferred(float content) const noexcept;
    [[nodiscard]] float resolve(float preferred, float available) const noexcept;
};




struct LayoutSpec
{
    class Animation
    {
    private:
        friend class Component;

        bool initialized_ = false;


    public:
        animation::Spring<Vector2> position; // Allocated top-left before the relative offset.
        animation::Spring<Vector2> size;


        Animation() noexcept;
    };


    LayoutSize width;
    LayoutSize height;
    Insets margin;
    std::optional<Alignment> horizontal;
    std::optional<Alignment> vertical;
    bool clamp_alignment = false; // Keep the aligned origin at or after the slot start.
    bool animate_position = false; // Animate changes to the position assigned by layout.
    bool animate_size = false; // Animate changes to the size assigned by layout.
    Animation animation;


    [[nodiscard]] static LayoutSpec aligned(Alignment horizontal, Alignment vertical) noexcept {
        LayoutSpec spec{};
        spec.horizontal = horizontal;
        spec.vertical = vertical;
        return spec;
    }

    [[nodiscard]] static LayoutSpec centered() noexcept { return aligned(Alignment::Center, Alignment::Center); }
};




}
