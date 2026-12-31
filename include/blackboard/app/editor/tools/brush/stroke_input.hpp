#pragma once

#include <cstddef>
#include <cstdint>

#include <deque>

#include <blackboard/app/editor/stroke/stroke.hpp>
#include <blackboard/app/editor/tools/brush/stabilizer.hpp>




namespace bb::editor
{




struct BrushStrokeSettings
{
    float point_spacing_factor = 0.18f; // Fraction of nominal width, in world units.
    float pressure_response_seconds = 0.1f;
    float pressure_reference_speed = 400.0f; // Logical screen pixels per second.
    float pressure_width_variation = 0.30f; // Fraction of nominal width above and below the midpoint.
    float widening_distance_per_unit = 5.0f; // Canvas distance required per unit of width gained. Zero removes the distance limit.
    float thickness_backfill_distance_factor = 1.5f; // Look-behind distance in nominal brush widths. Zero disables it.
    float thickness_backfill_strength = 0.45f; // Maximum share of the width contributed by later samples.
    float fast_start_distance_factor = 4.0f; // Maximum startup distance in nominal brush widths. Zero disables it.
    float fast_start_enter_speed = 650.0f; // Logical screen pixels per second.
    float fast_start_exit_speed = 450.0f; // Lower than the entry speed to avoid ending on small speed changes.
    BrushStabilizerSettings stabilization;
};


class BrushStrokeInput
{
private:
    enum class FastStart
    {
        Waiting,
        Uniform,
        Finished
    };


    struct RecentPoint
    {
        std::size_t index;
        double distance;
        float original_width;
    };


    Stroke stroke_{};
    uint64_t revision_ = 0;
    BrushStrokeSettings settings_;

    Vector2 last_screen_position_;
    double last_time_ = 0;
    float spacing_ = 0;
    float nominal_width_ = 0;
    float pressure_ = 0;
    bool has_preview_tip_ = false;
    Vector2 speed_{};

    std::deque<RecentPoint> recent_points_; // Only committed points; the provisional tip can be replaced.
    Vector2 last_world_position_{};
    float last_width_ = 0;
    double travelled_distance_ = 0;
    double travelled_screen_distance_ = 0;
    double backfill_distance_ = 0;

    FastStart fast_start_ = FastStart::Finished;
    double fast_start_distance_ = 0;
    double last_motion_time_ = 0;


public:
    [[nodiscard]] const Stroke& stroke() const noexcept { return stroke_; }
    [[nodiscard]] uint64_t revision() const noexcept { return revision_; }
    [[nodiscard]] Vector2 speed() const noexcept { return speed_; } // Screen pixels/s, then canvas units/s.
    [[nodiscard]] double screen_distance() const noexcept { return travelled_screen_distance_; }
    [[nodiscard]] double canvas_distance() const noexcept { return travelled_distance_; }
    [[nodiscard]] float nominal_width() const noexcept { return nominal_width_; }
    [[nodiscard]] float width_variation() const noexcept { return settings_.pressure_width_variation; }


    void begin(Vector2 screen_position, Vector2 position, double time, float width, Color color, const BrushStrokeSettings& settings = {}) noexcept;
    void sample(Vector2 screen_position, Vector2 position, double time, Color color) noexcept;
    void clear() noexcept;


private:
    void update_fast_start_speed(float speed) noexcept;
    [[nodiscard]] bool update_fast_start(float target_pressure, double duration, double step) noexcept;
    void update_recent_widths(double step, float width) noexcept;
    [[nodiscard]] float width_at_pressure(float pressure) const noexcept;
    [[nodiscard]] float approach_pressure(float target, double duration, double distance) const noexcept;
};




}
