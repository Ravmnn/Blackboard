#pragma once

#include <algorithm>

#include <raylib.h>
#include <raymath.h>




namespace bb::math
{




class Collisions
{
public:
    static bool point_inside_rectangle(const Vector2& point, const Rectangle& rectangle) noexcept
    {
        return point.x >= rectangle.x && point.x <= rectangle.x + rectangle.width &&
                point.y >= rectangle.y && point.y <= rectangle.y + rectangle.height;
    }


    static bool point_inside_rounded_rectangle(const Vector2& point, const Rectangle& rectangle, float radius) noexcept
    {
        if (rectangle.width <= 0 || rectangle.height <= 0)
            return false;

        const float corner = std::clamp(radius, 0.0f, std::min(rectangle.width, rectangle.height) / 2);
        const Vector2 inner = {
            std::clamp(point.x, rectangle.x + corner, rectangle.x + rectangle.width - corner),
            std::clamp(point.y, rectangle.y + corner, rectangle.y + rectangle.height - corner)
        };

        const float dx = point.x - inner.x;
        const float dy = point.y - inner.y;
        return dx * dx + dy * dy <= corner * corner;
    }


    static bool point_inside_circle(const Vector2& point, const Vector2& circle_center, const float radius) noexcept
    {
        return Vector2Distance(point, circle_center) <= radius;
    }
};




}
