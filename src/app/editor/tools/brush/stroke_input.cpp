#include <blackboard/app/editor/tools/brush/stroke_input.hpp>

#include <cmath>

#include <algorithm>

#include <raymath.h>




using
bb::editor::BrushStrokeInput,
bb::editor::StrokeGeometry;




void BrushStrokeInput::begin(const Vector2 screen_position, const Vector2 position, const double time, const float width, const Color color,
    const BrushStrokeSettings& settings) noexcept
{
    clear();

    stroke_.geometry = StrokeGeometry::Swept;
    settings_ = settings;
    settings_.pressure_response_seconds = std::max(0.001f, settings_.pressure_response_seconds);
    settings_.pressure_reference_speed = std::max(1.0f, settings_.pressure_reference_speed);
    settings_.pressure_width_variation = std::clamp(settings_.pressure_width_variation, 0.0f, 1.0f);
    settings_.widening_distance_per_unit = std::max(0.0f, settings_.widening_distance_per_unit);
    settings_.thickness_backfill_strength = std::clamp(settings_.thickness_backfill_strength, 0.0f, 1.0f);
    settings_.fast_start_enter_speed = std::max(0.0f, settings_.fast_start_enter_speed);
    settings_.fast_start_exit_speed = std::clamp(settings_.fast_start_exit_speed, 0.0f, settings_.fast_start_enter_speed);
    nominal_width_ = width;
    spacing_ = std::clamp(width * settings_.point_spacing_factor, 0.35f, 4.0f);
    pressure_ = 0.5f;
    last_screen_position_ = screen_position;
    last_time_ = time;
    last_motion_time_ = time;

    backfill_distance_ = settings_.thickness_backfill_strength > 0
        ? std::max(0.0, (double)width * settings_.thickness_backfill_distance_factor)
        : 0;
    fast_start_distance_ = std::max(0.0, (double)width * settings_.fast_start_distance_factor);
    fast_start_ = fast_start_distance_ > 0 ? FastStart::Waiting : FastStart::Finished;
    travelled_distance_ = 0;
    travelled_screen_distance_ = 0;
    last_world_position_ = position;
    last_width_ = width_at_pressure(pressure_);
    stroke_.points.push_back({ position, last_width_, color });
    if (backfill_distance_ > 0)
        recent_points_.push_back({ 0, 0, last_width_ });
    ++revision_;
}


void BrushStrokeInput::sample(const Vector2 screen_position, const Vector2 position, const double time, const Color color) noexcept
{
    if (stroke_.points.empty())
        return;

    const float screen_distance = Vector2Distance(last_screen_position_, screen_position);
    const double duration = std::max(time - last_time_, 0.001);
    last_time_ = time;
    speed_ = {};
    if (screen_distance == 0)
    {
        constexpr double IdleGraceSeconds = 0.05; // Allow for repeated pointer positions between input reports.
        if (fast_start_ == FastStart::Uniform && time - last_motion_time_ >= IdleGraceSeconds)
            fast_start_ = FastStart::Finished;

        return;
    }

    const float startup_speed = screen_distance / (float)std::max(time - last_motion_time_, 0.001);
    update_fast_start_speed(startup_speed); // The first raw movement decides, even inside a stabilizer's dead zone.
    last_screen_position_ = screen_position;
    last_motion_time_ = time;
    travelled_screen_distance_ += screen_distance;
    const float speed = screen_distance / (float)duration;
    const float target_pressure = 1.0f / (1.0f + speed / settings_.pressure_reference_speed);
    const double step = Vector2Distance(last_world_position_, position);
    speed_ = { speed, (float)(step / duration) };
    if (step <= 0)
        return;

    if (has_preview_tip_)
        stroke_.points.pop_back();

    const bool uniform_start = update_fast_start(target_pressure, duration, step);
    pressure_ = approach_pressure(target_pressure, duration, step);
    const float width = width_at_pressure(pressure_);
    if (backfill_distance_ > 0 && !uniform_start)
        update_recent_widths(step, width);

    travelled_distance_ += step;
    last_world_position_ = position;
    last_width_ = width;

    // Preserve real sample positions. Filling a long gap with interpolated knots would lock the curve to its chord.
    const float distance = Vector2Distance(stroke_.points.back().position, position);
    has_preview_tip_ = distance > 0 && distance < spacing_;
    if (distance > 0)
    {
        if (!has_preview_tip_ && backfill_distance_ > 0 && !uniform_start)
            recent_points_.push_back({ stroke_.points.size(), travelled_distance_, width });

        stroke_.points.push_back({ position, width, color });
    }

    ++revision_;
}


void BrushStrokeInput::clear() noexcept
{
    if (!stroke_.points.empty())
        ++revision_;

    stroke_.points.clear();
    recent_points_.clear();
    has_preview_tip_ = false;
    speed_ = {};
}




void BrushStrokeInput::update_fast_start_speed(const float speed) noexcept
{
    if (fast_start_ == FastStart::Finished)
        return;

    const float minimum_speed = fast_start_ == FastStart::Waiting ? settings_.fast_start_enter_speed : settings_.fast_start_exit_speed;
    fast_start_ = speed < minimum_speed ? FastStart::Finished : FastStart::Uniform;
}


bool BrushStrokeInput::update_fast_start(const float target_pressure, const double duration, const double step) noexcept
{
    if (fast_start_ != FastStart::Uniform)
        return false;

    const double remaining = fast_start_distance_ - travelled_distance_;
    // A sample can cross the cutoff. Freeze the prefix at the pressure on that boundary,
    // but keep the real sample beyond it at its normal width.
    const double portion = std::min(1.0, remaining / step);
    const float width = width_at_pressure(approach_pressure(target_pressure, duration * portion, step * portion));
    for (auto& point : stroke_.points)
        point.thickness = width;

    recent_points_.clear(); // Gradual backfill resumes only for points after the uniform prefix.
    fast_start_ = step < remaining ? FastStart::Uniform : FastStart::Finished;
    return step <= remaining;
}


void BrushStrokeInput::update_recent_widths(const double step, const float width) noexcept
{
    const double end_distance = travelled_distance_ + step;
    for (const auto& point : recent_points_)
    {
        const double start = (travelled_distance_ - point.distance) / backfill_distance_;
        const double end = std::min(1.0, (end_distance - point.distance) / backfill_distance_);
        const double midpoint = (start + end) / 2;

        // Integrate a linear falloff over the newly drawn distance, rather than applying a weight per frame.
        const float weight = (float)((end - start) * (2 - start - end)) * settings_.thickness_backfill_strength;
        const double midpoint_distance = point.distance + midpoint * backfill_distance_;
        const float t = (float)std::clamp((midpoint_distance - travelled_distance_) / step, 0.0, 1.0);
        const float sampled_width = std::lerp(last_width_, width, t);
        stroke_.points[point.index].thickness += (sampled_width - point.original_width) * weight;
    }

    while (!recent_points_.empty() && end_distance - recent_points_.front().distance >= backfill_distance_)
        recent_points_.pop_front(); // Keep the final blended width.
}


float BrushStrokeInput::width_at_pressure(const float pressure) const noexcept
{
    const float eased = pressure * pressure * (3.0f - 2.0f * pressure);
    return nominal_width_ * (1.0f + settings_.pressure_width_variation * (2.0f * eased - 1.0f));
}


float BrushStrokeInput::approach_pressure(const float target, const double duration, const double distance) const noexcept
{
    const float next = std::lerp(pressure_, target, (float)-std::expm1(-duration / settings_.pressure_response_seconds));
    const float max_width_per_pressure = 3.0f * nominal_width_ * settings_.pressure_width_variation; // Peak slope of the width easing.
    if (next <= pressure_ || max_width_per_pressure <= 0 || settings_.widening_distance_per_unit == 0)
        return next;

    // A short step before a stop must not lay down a much wider disk at the tip.
    const double allowed_widening = distance / settings_.widening_distance_per_unit;
    const float allowed_increase = (float)(allowed_widening / max_width_per_pressure);
    return std::min(next, pressure_ + allowed_increase);
}
