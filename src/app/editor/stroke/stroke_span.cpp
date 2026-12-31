#include <blackboard/app/editor/stroke/stroke_span.hpp>

#include <cmath>

#include <blackboard/app/editor/stroke/stroke_mesh.hpp>
#include <blackboard/math/segment.hpp>




using
bb::editor::StrokeSpan,
bb::editor::StrokeMeshNode,
bb::math::Segment;




StrokeSpan::StrokeSpan(const StrokeMeshNode& first, const StrokeMeshNode& second) noexcept :
    start(first.position()),
    end(second.position()),
    axis(Vector2Normalize(end - start)),
    length(Vector2Distance(start, end)),
    start_radius(first.half_thickness()),
    end_radius(second.half_thickness())
{
    if (length == 0)
        axis = { 1, 0 };
}


bool StrokeSpan::contains(const Vector2 point) const noexcept
{
    if (std::max(start_radius, end_radius) <= 0)
        return false;

    const float radius_difference = start_radius - end_radius;
    if (length <= std::abs(radius_difference))
        return radius_difference >= 0 ? Vector2Distance(point, start) <= start_radius : Vector2Distance(point, end) <= end_radius;

    const Vector2 offset = point - start;
    const float along = Vector2DotProduct(offset, axis);
    const float across = std::abs(Vector2DotProduct(offset, { -axis.y, axis.x }));
    const float slope = radius_difference / length;
    const float perpendicular = std::sqrt(1 - slope * slope);
    const float tangent_position = perpendicular * along - slope * across;
    if (tangent_position < 0)
        return Vector2Distance(point, start) <= start_radius;
    if (tangent_position > perpendicular * length)
        return Vector2Distance(point, end) <= end_radius;

    return perpendicular * across + slope * along <= start_radius;
}


bool StrokeSpan::intersects(const Segment& segment) const noexcept
{
    if (std::max(start_radius, end_radius) <= 0)
        return false;

    if (Segment::distance_to_segment(segment, start) <= start_radius ||
        Segment::distance_to_segment(segment, end) <= end_radius)
        return true;

    const float radius_difference = start_radius - end_radius;
    if (length <= std::abs(radius_difference))
        return false; // The larger cap contains the smaller one.

    if (contains(segment.start) || contains(segment.end))
        return true;

    const float slope = radius_difference / length;
    const float perpendicular = std::sqrt(1 - slope * slope);
    for (const float side : { -perpendicular, perpendicular })
    {
        const Vector2 tangent_start = world_position({ slope * start_radius, side * start_radius });
        const Vector2 tangent_end = world_position({ length + slope * end_radius, side * end_radius });
        if (Segment::intersects(segment, { tangent_start, tangent_end }))
            return true;
    }

    return false;
}


Vector2 StrokeSpan::world_position(const Vector2 local) const noexcept
{
    return start + axis * local.x + Vector2{ -axis.y, axis.x } * local.y;
}
