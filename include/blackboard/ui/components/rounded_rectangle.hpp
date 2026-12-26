#pragma once

#include <blackboard/math/rect.hpp>
#include <blackboard/rendering/effects/rounded_rectangle.hpp>
#include <blackboard/ui/style.hpp>
#include <blackboard/ui/components/shape.hpp>




namespace bb::ui
{




class RoundedRectangle : public Shape
{
private:
    friend class Panel;

    rendering::RoundedRectangleEffect effect_;

    [[nodiscard]] float corner_radius(Vector2 bounds_size) const noexcept;
    void update_effect(Vector2 position, Vector2 size) noexcept;


public:
    animation::Spring<Vector2> size;
    animation::ExponentialInterpolation<float> radius;

    unsigned int resolution = 32;


    RoundedRectangle(const Vector2& position, const Vector2& size, const RoundedRectangleStyle& style = {}) noexcept;


    [[nodiscard]] Vector2 half_size() const noexcept { return box_size() / 2; }


    void set_normalized_radius(const float normalized_radius) noexcept {
        radius.target = math::Rect::get_corner_radius_from_normalized(box_size(), normalized_radius);
    }


protected:
    [[nodiscard]] Vector2 intrinsic_size() const noexcept override { return size.current; }
    [[nodiscard]] float corner_radius() const noexcept;
    void update_geometry() noexcept override;
    void update_effect() noexcept;

    void draw_self() noexcept override;
    void draw_both() noexcept;
    void draw_fill() noexcept;
    void draw_outline() noexcept;

    void draw_quad() const noexcept;
};




}
