#pragma once

#include <array>
#include <span>
#include <vector>

#include <raylib.h>




namespace bb::editor
{




class Trail
{
public:
    static constexpr int MaxSamples = 144;


private:
    struct Point
    {
        Vector2 screen_position;
        float radius;
    };


    static constexpr int CurveSteps = 6;
    static constexpr int MaxPoints = MaxSamples / CurveSteps;

    std::vector<Point> points_;


public:
    Color color = WHITE;
    float decay = 1;
    float fraction_decay = 0;
    bool emit = true;


    void update(Vector2 screen_position, float radius) noexcept;
    void clear() noexcept { points_.clear(); }


    // Sample xy stays in screen space; z is the radius in canvas units.
    [[nodiscard]] std::span<Vector3> sample_curve(std::array<Vector3, MaxSamples>& samples) const noexcept;
};




}
