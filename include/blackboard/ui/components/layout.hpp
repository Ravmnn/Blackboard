#pragma once

#include <blackboard/ui/components/component.hpp>




namespace bb::ui
{




class Layout final : public Component
{
public:
    enum class Direction : std::uint8_t { Row, Column, Overlay };
    enum class Alignment : std::uint8_t { Start, Center, End };

    struct Metrics
    {
        Vector2 padding = {};
        float spacing = 0;
        Alignment horizontal = Alignment::Start;
        Alignment vertical = Alignment::Start;
    };


private:
    Direction direction_;
    Vector2 size_;
    Metrics metrics_;
    float scale_ = 1;


public:
    Layout(Direction direction, Vector2 position, Vector2 size, Metrics metrics) noexcept;

    void resize(Vector2 size) noexcept;
    void set_scale(float scale) noexcept; // Scales padding and spacing, not child bounds.
    [[nodiscard]] Rectangle bounding_box() const noexcept override;


private:
    void arrange() noexcept override;
    void draw_self() noexcept override {}

    void arrange_overlay(Vector2 origin, Vector2 available) noexcept;
    void arrange_linear(Vector2 origin, Vector2 available) noexcept;
    [[nodiscard]] float measure_linear_length(bool row, float spacing) const noexcept;

    [[nodiscard]] static float aligned_offset(Alignment alignment, float space) noexcept;
};




}
