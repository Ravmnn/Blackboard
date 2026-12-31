#pragma once

#include <raylib.h>




namespace bb::math { class Segment; }


namespace bb::editor
{




class StrokeMeshNode;


// The convex hull of two ink disks is one segment of the rendered sweep.
class StrokeSpan
{
public:
    Vector2 start;
    Vector2 end;
    Vector2 axis;
    float length;
    float start_radius;
    float end_radius;


    StrokeSpan(const StrokeMeshNode& first, const StrokeMeshNode& second) noexcept;


    [[nodiscard]] bool contains(Vector2 point) const noexcept;
    [[nodiscard]] bool intersects(const math::Segment& segment) const noexcept;
    [[nodiscard]] Vector2 world_position(Vector2 local) const noexcept;
};




}
