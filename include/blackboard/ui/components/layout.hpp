#pragma once

#include <blackboard/ui/components/component.hpp>




namespace bb::ui
{




class Layout : public Component
{
public:
    enum class Direction : std::uint8_t { Row, Column, Overlay };
    using Alignment = ui::Alignment;

    struct Metrics
    {
        Vector2 padding = {}; // Symmetric insets added to Component::padding.
        float spacing = 0;
        Alignment horizontal = Alignment::Start;
        Alignment vertical = Alignment::Start;


        [[nodiscard]] static Metrics aligned(Alignment horizontal, Alignment vertical) noexcept {
            Metrics metrics{};
            metrics.horizontal = horizontal;
            metrics.vertical = vertical;
            return metrics;
        }

        [[nodiscard]] static Metrics centered() noexcept { return aligned(Alignment::Center, Alignment::Center); }
    };


private:
    struct FillPass
    {
        float total = 0;
        float limited_total = 0;
        size_t free_count = 0;
    };


    Direction direction_;
    Vector2 size_;
    float scale_ = 1;


public:
    Metrics metrics; // Read on each layout pass.


    Layout(Direction direction, Vector2 position, Vector2 size, Metrics metrics) noexcept;
    explicit Layout(Direction direction) noexcept;
    Layout(Direction direction, Metrics metrics) noexcept;

    void resize(Vector2 size) noexcept;
    void set_scale(float scale) noexcept; // Scales padding and spacing, not child bounds.


protected:
    void draw_debug() const noexcept override;


private:
    [[nodiscard]] Vector2 intrinsic_size() const noexcept override { return size_; }
    [[nodiscard]] Insets content_padding() const noexcept override;
    [[nodiscard]] Vector2 measure_content(Vector2 available) const noexcept override;
    void arrange() noexcept override;
    void draw_self() noexcept override {}

    void arrange_linear(Rectangle content) noexcept;
    [[nodiscard]] float place_linear_child(Component& child, Rectangle content, float offset) const noexcept;
    [[nodiscard]] float size_linear_children(Rectangle content) noexcept;
    [[nodiscard]] float distribute_fill(float remaining, size_t flexible_count) noexcept;
    [[nodiscard]] FillPass apply_fill_share(float share) noexcept;
    [[nodiscard]] const LayoutSize& main_axis_size(const Component& child) const noexcept;
    [[nodiscard]] float spacing() const noexcept;
};




}
