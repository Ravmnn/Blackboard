#include <blackboard/app/editor/stroke/trail.hpp>

#include <algorithm>

#include <raymath.h>




using bb::editor::Trail;




void Trail::update(const Vector2 screen_position, const float radius) noexcept
{
    if (!emit || radius <= 0)
    {
        clear();
        return;
    }

    for (auto& point : points_)
        point.radius = std::max(0.0f, point.radius * (1.0f - fraction_decay) - decay);

    const auto first_live = std::find_if(points_.begin(), points_.end(),
        [](const Point& point) { return point.radius > 0; });
    // Keep one zero-radius anchor for the taper or the next movement from rest.
    const auto tail = first_live == points_.begin() ? first_live : first_live - 1;
    points_.erase(points_.begin(), tail);

    // Refreshing the head at rest would keep the final segment visible indefinitely.
    if (!points_.empty() && Vector2DistanceSqr(points_.back().screen_position, screen_position) == 0)
        return;

    if (points_.size() == MaxPoints)
        points_.erase(points_.begin());

    points_.push_back({ screen_position, radius });
}




std::span<Vector3> Trail::sample_curve(std::array<Vector3, MaxSamples>& samples) const noexcept
{
    if (points_.size() < 2 || color.a == 0)
        return { };

    Vector3 previous{ points_.front().screen_position.x, points_.front().screen_position.y, 0 };
    size_t count = 0;
    samples[count++] = previous;

    for (size_t i = 1; i + 1 < points_.size(); ++i)
    {
        const Point& point = points_[i];
        const Point& next_point = points_[i + 1];
        const Vector3 control{ point.screen_position.x, point.screen_position.y, point.radius };
        const Vector3 next{ next_point.screen_position.x, next_point.screen_position.y, next_point.radius };
        const Vector3 start = Vector3Lerp(previous, control, 0.5f);
        const Vector3 end = Vector3Lerp(control, next, 0.5f);

        // Round each corner between the midpoints of its neighboring segments.
        if (i == 1)
            samples[count++] = start;

        for (int step = 1; step <= CurveSteps; ++step)
        {
            const float t = (float)step / CurveSteps;
            samples[count++] = Vector3Lerp(Vector3Lerp(start, control, t), Vector3Lerp(control, end, t), t);
        }

        previous = control;
    }

    const Point& head = points_.back();
    samples[count++] = { head.screen_position.x, head.screen_position.y, head.radius };
    return { samples.data(), count };
}
