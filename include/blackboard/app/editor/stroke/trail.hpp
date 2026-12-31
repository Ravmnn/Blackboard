#pragma once

#include <array>
#include <vector>

#include <blackboard/drawable.hpp>
#include <blackboard/rendering/effects/effect.hpp>




namespace bb::editor
{




class Trail : public Drawable
{
public:
    struct Body
    {
        static constexpr int NodeCount = 24;

        Vector2 position = { };
        std::array<float, NodeCount> radii = { };
        float extent = 0;
        Color color = WHITE;
        Color outline_color = WHITE;
        float outline_thickness = 0;
    };


private:
    struct Point
    {
        Vector2 position;
        float radius;
    };


    // The shader evaluates the whole path at once so overlapping segments don't accumulate alpha.
    static constexpr int MaxSamples = 144;
    static constexpr int CurveSteps = 6;
    static constexpr int MaxPoints = MaxSamples / CurveSteps;

    std::vector<Point> points_;
    rendering::Effect effect_;
    const int samples_location_ = GetShaderLocation(effect_.shader(), "u_samples[0]");
    const int radii_location_ = GetShaderLocation(effect_.shader(), "u_radii[0]");
    rendering::EffectProperty<int> sample_count_{ effect_.shader(), "u_sample_count", 0 };
    rendering::EffectProperty<Color> color_uniform_{ effect_.shader(), "u_trail_color", WHITE };
    rendering::EffectProperty<int> draw_body_{ effect_.shader(), "u_draw_body", 0 };
    rendering::EffectProperty<Vector2> body_position_{ effect_.shader(), "u_position", { } };
    rendering::EffectProperty<Color> body_color_{ effect_.shader(), "u_color", WHITE };
    rendering::EffectProperty<Color> outline_color_{ effect_.shader(), "u_outline_color", WHITE };
    rendering::EffectProperty<float> outline_thickness_{ effect_.shader(), "u_outline_thickness", 0 };


public:
    Color color = WHITE;
    float decay = 1;
    float fraction_decay = 0;
    bool emit = true;


    Trail() noexcept;


    void update(Vector2 position, float radius) noexcept;
    void draw() noexcept override;
    void draw_with_body(const Body& body) noexcept;
    void clear() noexcept { points_.clear(); }


private:
    void draw_path(const Body* body) noexcept;
    [[nodiscard]] int sample_curve(std::array<Vector3, MaxSamples>& samples) const noexcept;
};




}
