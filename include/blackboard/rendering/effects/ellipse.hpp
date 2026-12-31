#pragma once

#include <blackboard/rendering/effects/effect.hpp>




namespace bb::rendering
{




class EllipseEffect : public rendering::Effect
{
public:
    rendering::EffectProperty<Vector2> position;
    rendering::EffectProperty<Vector2> size;
    rendering::EffectProperty<float> rotation;
    rendering::EffectProperty<Color> color;
    rendering::EffectProperty<Color> outline_color;
    rendering::EffectProperty<float> outline_thickness;
    rendering::EffectProperty<float> antialiasing;
    rendering::EffectProperty<int> outline_only;
    rendering::EffectProperty<int> fill_only;


    EllipseEffect() noexcept;
    explicit EllipseEffect(const Shader& program) noexcept;


    void update() noexcept override;
};




}
