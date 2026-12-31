#include <blackboard/app/editor/stroke/stroke_mesh_collider.hpp>

#include <blackboard/math/collisions.hpp>
#include <blackboard/app/editor/stroke/stroke_span.hpp>




using
bb::math::Segment,
bb::math::Collisions,
bb::editor::StrokeMesh,
bb::editor::StrokeMeshNode,
bb::editor::StrokeMeshCollider;




StrokeMesh* StrokeMeshCollider::get_stroke_intersecting_segment(std::vector<StrokeMesh>& strokes, const math::Segment& segment) noexcept
{
    for (auto& stroke : strokes)
        if (stroke_intersects_with_segment(stroke, segment))
            return &stroke;

    return nullptr;
}


StrokeMesh* StrokeMeshCollider::get_stroke_containing_point(std::vector<StrokeMesh>& strokes, const Vector2& point) noexcept
{
    for (auto& stroke : strokes)
        if (stroke_contains_point(stroke, point))
            return &stroke;

    return nullptr;
}




StrokeMeshNode* StrokeMeshCollider::get_stroke_mesh_node_colliding_with_point(StrokeMesh& stroke, const Vector2& point, const float radius) noexcept
{
    if (stroke.empty())
        return nullptr;

    for (auto& node : stroke)
        if (Collisions::point_inside_circle(point, node.position(), radius))
            return &node;

    return nullptr;
}


StrokeMeshNode* StrokeMeshCollider::get_stroke_mesh_node_segment_colliding_with_point(StrokeMesh& stroke, const Vector2& point) noexcept
{
    if (stroke.empty())
        return nullptr;

    if (stroke.geometry == StrokeGeometry::Swept)
    {
        if (stroke.size() == 1)
            return StrokeSpan(stroke.front(), stroke.front()).contains(point) ? stroke.data() : nullptr;

        for (size_t i = 1; i < stroke.size(); ++i)
            if (StrokeSpan(stroke[i - 1], stroke[i]).contains(point))
                return &stroke[i - 1];

        return nullptr;
    }

    if (stroke.size() == 1 && Collisions::point_inside_circle(point, stroke[0].position(), stroke[0].half_thickness()))
        return stroke.data();

    for (size_t i = 0; i < stroke.size() - 1; i++)
        if (Segment::is_point_in_segment({ stroke[i].position(), stroke[i + 1].position() }, point, stroke[i].half_thickness()))
            return &stroke[i];

    return nullptr;
}


StrokeMeshNode* StrokeMeshCollider::get_stroke_mesh_node_intersecting_with_segment(StrokeMesh& stroke, const math::Segment& segment) noexcept
{
    if (stroke.empty())
        return nullptr;

    if (stroke.geometry == StrokeGeometry::Swept)
    {
        if (stroke.size() == 1)
            return StrokeSpan(stroke.front(), stroke.front()).intersects(segment) ? stroke.data() : nullptr;

        for (size_t i = 1; i < stroke.size(); ++i)
            if (StrokeSpan(stroke[i - 1], stroke[i]).intersects(segment))
                return &stroke[i - 1];

        return nullptr;
    }

    if (stroke.size() == 1 && Segment::is_point_in_segment(segment, stroke[0].position(), stroke[0].half_thickness()))
        return stroke.data();

    for (size_t i = 0; i < stroke.size() - 1; i++)
    {
        const Segment stroke_segment = { stroke[i].position(), stroke[i + 1].position() };
        const float radius = std::max(stroke[i].half_thickness(), stroke[i + 1].half_thickness());

        if (Segment::intersects(stroke_segment, segment) ||
            Segment::is_point_in_segment(segment, stroke_segment.start, radius) ||
            Segment::is_point_in_segment(segment, stroke_segment.end, radius) ||
            Segment::is_point_in_segment(stroke_segment, segment.start, radius) ||
            Segment::is_point_in_segment(stroke_segment, segment.end, radius))
            return &stroke[i];
    }

    return nullptr;
}
