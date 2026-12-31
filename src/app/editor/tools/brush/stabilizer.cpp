#include <blackboard/app/editor/tools/brush/stabilizer.hpp>

#include <cmath>

#include <algorithm>

#include <raymath.h>




using
bb::editor::BrushStabilizationMode,
bb::editor::BrushStabilizer,
bb::editor::BrushStabilizerSettings;




void BrushStabilizer::begin(const Vector2 pointer, const double time, const BrushStabilizerSettings& settings) noexcept
{
    settings_ = settings;
    settings_.response_ms = std::max(0.0f, settings_.response_ms);
    settings_.adaptive_speed = std::max(1.0f, settings_.adaptive_speed);
    settings_.radius_px = std::max(0.0f, settings_.radius_px);
    last_pointer_ = position_ = pointer;
    last_motion_time_ = time;
}


Vector2 BrushStabilizer::sample(const Vector2 pointer, const double time) noexcept
{
    if (!enabled())
        return pointer;

    const Vector2 movement = pointer - last_pointer_;
    if (movement.x == 0 && movement.y == 0)
        return position_; // Holding or releasing in place must not move the ink tip.

    switch (settings_.mode)
    {
    case BrushStabilizationMode::Fixed:
    case BrushStabilizationMode::Adaptive:
        position_ = smooth(movement, std::max(time - last_motion_time_, 0.001));
        break;

    case BrushStabilizationMode::LazyRadius:
    {
        const Vector2 offset = pointer - position_;
        const float distance = Vector2Length(offset);
        if (distance > settings_.radius_px)
            position_ = pointer - offset * (settings_.radius_px / distance);
        break;
    }

    case BrushStabilizationMode::Off:
        break;
    }

    last_pointer_ = pointer;
    last_motion_time_ = time;
    return position_;
}


Vector2 BrushStabilizer::smooth(const Vector2 movement, const double elapsed) const noexcept
{
    if (settings_.response_ms <= 0)
        return last_pointer_ + movement;

    double response = settings_.response_ms / 1000.0;
    if (settings_.mode == BrushStabilizationMode::Adaptive)
        response /= 1 + Vector2Length(movement) / (elapsed * settings_.adaptive_speed);

    // Don't count a long pause as time spent following the next pointer movement.
    const double ratio = std::min(elapsed, 0.05) / response;
    const double follow = -std::expm1(-ratio);
    // Integrate the straight motion between reports instead of holding the new position for a full frame.
    return Vector2Lerp(position_, last_pointer_, (float)follow) + movement * (float)(1 - follow / ratio);
}
