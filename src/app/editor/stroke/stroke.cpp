#include <blackboard/app/editor/stroke/stroke.hpp>

#include <raymath.h>

#include <blackboard/animation/interpolate.hpp>




using
bb::editor::Stroke,
bb::editor::StrokePoint;




StrokePoint StrokePoint::interpolate(const StrokePoint& first, const StrokePoint& second, const float t) noexcept
{
    using bb::animation::Interpolate;

    return {
        Vector2Lerp(first.position, second.position, t),
        Interpolate::linear(first.thickness, second.thickness, t),
        Interpolate::linear(first.color, second.color, t),
        Interpolate::linear(first.outline_thickness, second.outline_thickness, t),
        Interpolate::linear(first.outline_color, second.outline_color, t)
    };
}




void Stroke::set_color(const Color& color) noexcept
{
    for (auto& point : points)
        point.color = color;
}


void Stroke::set_outline_color(const Color& color) noexcept
{
    for (auto& point : points)
        point.outline_color = color;
}


void Stroke::set_alpha(const uint8_t alpha) noexcept
{
    for (auto& point : points)
        point.color.a = alpha;
}


void Stroke::set_outline_alpha(const uint8_t alpha) noexcept
{
    for (auto& point : points)
        point.outline_color.a = alpha;
}