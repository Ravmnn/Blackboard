#pragma once

#include <raylib.h>




namespace bb::editor
{




enum class BrushStabilizationMode
{
    Off,
    Fixed,
    Adaptive,
    LazyRadius
};


struct BrushStabilizerSettings
{
    BrushStabilizationMode mode = BrushStabilizationMode::Off;
    float response_ms = 45.0f; // Time constant for fixed smoothing and maximum time constant for adaptive smoothing.
    float adaptive_speed = 450.0f; // Logical pixels/s at which the adaptive time constant is halved.
    float radius_px = 12.0f; // Logical screen pixels.
};


class BrushStabilizer
{
private:
    BrushStabilizerSettings settings_;
    Vector2 last_pointer_{};
    Vector2 position_{};
    double last_motion_time_ = 0;


public:
    [[nodiscard]] bool enabled() const noexcept { return settings_.mode != BrushStabilizationMode::Off; }


    void begin(Vector2 pointer, double time, const BrushStabilizerSettings& settings) noexcept;
    [[nodiscard]] Vector2 sample(Vector2 pointer, double time) noexcept;


private:
    [[nodiscard]] Vector2 smooth(Vector2 movement, double elapsed) const noexcept;
};




}
