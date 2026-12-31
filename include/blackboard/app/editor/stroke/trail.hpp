#pragma once

#include <array>
#include <vector>

#include <blackboard/drawable.hpp>
#include <blackboard/rendering/effects/ellipse.hpp>




namespace bb::editor
{




class Trail : public Drawable
{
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
    rendering::EllipseEffect effect_;
    const int samples_location_ = GetShaderLocation(effect_.shader(), "u_samples[0]");
    rendering::EffectProperty<int> sample_count_{ effect_.shader(), "u_sample_count", 0 };
    rendering::EffectProperty<Color> color_uniform_{ effect_.shader(), "u_trail_color", WHITE };
    rendering::EffectProperty<int> draw_body_{ effect_.shader(), "u_draw_body", 0 };


public:
    Color color = WHITE;
    float decay = 1;
    float fraction_decay = 0;
    bool emit = true;


    Trail() noexcept;


    void update(Vector2 position, float radius) noexcept;
    void draw() noexcept override;
    [[nodiscard]] bool draw_with_body(const rendering::EllipseEffect& body, float stretch) noexcept;
    void clear() noexcept { points_.clear(); }


private:
    bool draw_path(const rendering::EllipseEffect* body, float stretch) noexcept;
    [[nodiscard]] int sample_curve(std::array<Vector3, MaxSamples>& samples) const noexcept;
};




}
