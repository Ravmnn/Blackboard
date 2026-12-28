#pragma once

#include <blackboard/ui/components/component.hpp>




namespace bb::ui
{




class RadialLayout : public Component
{
public:
    animation::Spring<float> radius;


    explicit RadialLayout(float radius = 0) noexcept;
    RadialLayout(const Vector2& position, float radius) noexcept;


protected:
    [[nodiscard]] Vector2 intrinsic_size() const noexcept override;
    void arrange() noexcept override;

    void draw_self() noexcept override {}


    virtual Vector2 get_position_for_child(Component& child, size_t index, size_t count) noexcept;
};




}
