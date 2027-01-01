#pragma once

#include <span>

#include <blackboard/rendering/effects/effect.hpp>




namespace bb::rendering
{




class BubbleEffect : public Effect
{
private:
    const int radii_location_;
    const int samples_location_;
    EffectProperty<int> draw_body_;
    EffectProperty<Vector2> position_;
    EffectProperty<Color> color_;
    EffectProperty<Color> outline_color_;
    EffectProperty<float> outline_thickness_;
    EffectProperty<int> sample_count_;
    EffectProperty<Color> trail_color_;


public:
    BubbleEffect(int node_count, int max_samples) noexcept;


    void set_body(Vector2 position, std::span<const float> radii, Color color, Color outline_color, float outline_thickness) noexcept;
    void set_trail(std::span<const Vector3> samples, Color color) noexcept;
};




}
