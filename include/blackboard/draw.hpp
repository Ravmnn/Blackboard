#pragma once

#include <cstdint>
#include <cmath>

#include <blackboard/math/rect.hpp>
#include <blackboard/rendering/effects/rounded_rectangle.hpp>
#include <blackboard/rendering/effects/ellipse.hpp>

#include <raymath.h>




namespace bb
{




struct SectionTriangle
{
    Vector2 center;
    Vector2 current;
    Vector2 next;
};


class Draw
{
public:
    static void texture(const Texture& texture, const Vector2& position)
    {
        DrawTextureV(texture, position, WHITE);
    }


    static void texture(const Texture& texture, const Vector2& position, const Vector2& size)
    {
        DrawTexturePro(texture, { 0, 0, (float)texture.width, (float)texture.height }, math::Rect::from_position_and_size(position, size), {}, 0, WHITE);
    }




    static void sdf_rounded_rectangle(rendering::RoundedRectangleEffect& effect) noexcept
    {
        effect.enable();
        rounded_rectangle(effect.position, effect.size, effect.radius, effect.color);
        effect.disable();
    }


    static void sdf_rounded_rectangle_fill(rendering::RoundedRectangleEffect& effect) noexcept
    {
        effect.fill_only.set_value_and_update(true);
        effect.enable();
        rounded_rectangle(effect.position, effect.size, effect.radius, effect.color);
        effect.disable();
        effect.fill_only.set_value_and_update(false);
    }


    static void sdf_rounded_rectangle_outline(rendering::RoundedRectangleEffect& effect) noexcept
    {
        effect.outline_only.set_value_and_update(true);
        effect.enable();
        rounded_rectangle(effect.position, effect.size, effect.radius, effect.color);
        effect.disable();
        effect.outline_only.set_value_and_update(false);
    }


    static void sdf_ellipse(rendering::EllipseEffect& effect) noexcept
    {
        effect.enable();
        ellipse(effect.position, effect.size.value.x, effect.size.value.y, effect.color);
        effect.disable();
    }


    static void sdf_ellipse_fill(rendering::EllipseEffect& effect) noexcept
    {
        effect.fill_only.set_value_and_update(true);
        effect.enable();
        ellipse(effect.position, effect.size.value.x, effect.size.value.y, effect.color);
        effect.disable();
        effect.fill_only.set_value_and_update(false);
    }


    static void sdf_ellipse_outline(rendering::EllipseEffect& effect) noexcept
    {
        effect.outline_only.set_value_and_update(true);
        effect.enable();
        ellipse(effect.position, effect.size.value.x, effect.size.value.y, effect.color);
        effect.disable();
        effect.outline_only.set_value_and_update(false);
    }


    static void sdf_stretched_ellipse(const float stretch, rendering::EllipseEffect& effect) noexcept
    {
        const Vector2 old_size = effect.size;

        effect.size.set_value_and_update({ effect.size.value.x + stretch, effect.size.value.y });
        sdf_ellipse(effect);
        effect.size.set_value_and_update(old_size);
    }


    static void sdf_stretched_ellipse_fill(const float stretch, rendering::EllipseEffect& effect) noexcept
    {
        const Vector2 old_size = effect.size;

        effect.size.set_value_and_update({ effect.size.value.x + stretch, effect.size.value.y });
        sdf_ellipse_fill(effect);
        effect.size.set_value_and_update(old_size);
    }


    static void sdf_stretched_ellipse_outline(const float stretch, rendering::EllipseEffect& effect) noexcept
    {
        const Vector2 old_size = effect.size;

        effect.size.set_value_and_update({ effect.size.value.x + stretch, effect.size.value.y });
        sdf_ellipse_outline(effect);
        effect.size.set_value_and_update(old_size);
    }




    static void rounded_rectangle(const Rectangle& rectangle, const float radius, const Color& color = WHITE, const uint32_t resolution = 32)
    {
        rounded_rectangle({ rectangle.x, rectangle.y }, { rectangle.width, rectangle.height }, radius, color, resolution, false);
    }


    static void rounded_rectangle_outline(const Rectangle& rectangle, const float radius, const float thickness, const Color& color = WHITE, const uint32_t resolution = 32)
    {
        rounded_rectangle_outline({ rectangle.x, rectangle.y }, { rectangle.width, rectangle.height }, radius, thickness, color, resolution, false);
    }


    static void rounded_rectangle(const Vector2& position, const Vector2& size, const float radius, const Color& color = WHITE, const uint32_t resolution = 32, const bool use_center_coordinate = true)
    {
        // this project uses center coordinates for rectangles instead of top-left, so conversion is necessary when using raylib's API

        const Vector2 final_position = use_center_coordinate ? Vector2{ position.x - size.x / 2, position.y - size.y / 2 } : position;
        const float normalized_radius = math::Rect::get_normalized_radius(size, radius);
        DrawRectangleRounded({ final_position.x, final_position.y, size.x, size.y }, normalized_radius, (int)resolution, color);
    }


    static void rounded_rectangle_outline(const Vector2& position, const Vector2& size, const float radius, const float thickness, const Color& color = WHITE, const uint32_t resolution = 32, const bool use_center_coordinate = true)
    {
        const Vector2 final_position = use_center_coordinate ? Vector2{ position.x - size.x / 2, position.y - size.y / 2 } : position;
        const float normalized_radius = math::Rect::get_normalized_radius(size, radius);
        DrawRectangleRoundedLinesEx({ final_position.x, final_position.y, size.x, size.y }, normalized_radius, (int)resolution, thickness, color);
    }




    static void stretched_ellipse(const Vector2& center, const float radius, const float stretch, const Color& color = WHITE, const uint32_t resolution = 32) noexcept
    {
        ellipse(center, radius + stretch, radius, color, resolution);
    }


    static void stretched_ellipse_outline(const Vector2& center, const float radius, const float stretch, const float thickness, const Color& color = WHITE, const uint32_t resolution = 32) noexcept
    {
        ellipse_outline(center, radius + stretch, radius, thickness, color, resolution);
    }




    static void ellipse(const Vector2& center, const float radius_x, const float radius_y, const Color& color = WHITE, const uint32_t resolution = 32) noexcept
    {
        for (size_t i = 0; i < resolution; i++)
            draw_triangle(calculate_ellipse_triangle(center, radius_x, radius_y, resolution, i), color);
    }


    static void ellipse_outline(const Vector2& center, const float radius_x, const float radius_y, const float thickness, const Color& color = WHITE, const uint32_t resolution = 32) noexcept
    {
        std::vector<SectionTriangle> triangles;
        triangles.reserve(resolution);

        for (size_t i = 0; i < resolution; i++)
            triangles.push_back(calculate_ellipse_triangle(center, radius_x, radius_y, resolution, i));

        draw_spline_outline(triangles, thickness, color);
    }




    static void semi_circle(const Vector2& center, const Vector2& direction, const float radius, const Color& color = WHITE, const uint32_t resolution = 32) noexcept
    {
        for (size_t i = 0; i < resolution; i++)
            draw_triangle(calculate_semi_circle_section_triangle(center, direction, radius, i, resolution), color);
    }




    static void circle(const Vector2& center, const float radius, const Color& color = WHITE, const uint32_t resolution = 32) noexcept
    {
        circle_section(center, radius, 0, 360, color, resolution);
    }


    static void circle_outline(const Vector2& center, const float radius, const float thickness, const Color& color = WHITE, const uint32_t resolution = 32) noexcept
    {
        circle_section_outline(center, radius, 0, 360, thickness, color, resolution);
    }



    static void circle_section(const Vector2& center, const float radius, const float start_angle, const float end_angle, const Color& color = WHITE, const uint32_t resolution = 32) noexcept
    {
        const float angle_step = calculate_circle_section_angle_step(start_angle, end_angle, resolution);

        for (size_t i = 0; i < resolution; i++)
            draw_triangle(calculate_circle_section_triangle(center, radius, start_angle, angle_step, i), color);
    }


    static void circle_section_outline(const Vector2& center, const float radius, const float start_angle, const float end_angle, const float thickness, const Color& color = WHITE, const uint32_t resolution = 32) noexcept
    {
        const float angle_step = calculate_circle_section_angle_step(start_angle, end_angle, resolution);

        std::vector<SectionTriangle> triangles;
        triangles.reserve(resolution);

        for (size_t i = 0; i < resolution; i++)
            triangles.push_back(calculate_circle_section_triangle(center, radius, start_angle, angle_step, i));

        draw_spline_outline(triangles, thickness, color);
    }








    static std::vector<SectionTriangle> calculate_semi_circle_section_triangles(const Vector2& center, const Vector2& direction, const float radius, const uint32_t resolution = 32) noexcept
    {
        std::vector<SectionTriangle> triangles;
        triangles.reserve(resolution);

        for (size_t i = 0; i < resolution; i++)
            triangles.push_back(calculate_semi_circle_section_triangle(center, direction, radius, i, resolution));

        return triangles;
    }


    static SectionTriangle calculate_semi_circle_section_triangle(const Vector2& center, const Vector2& direction, const float radius, const size_t i, const uint32_t resolution) noexcept
    {
        constexpr float HalfPI = PI / 2;
        const float angle_step = PI / (float)resolution;

        const float base_angle = std::atan2(direction.y, direction.x);

        const float current_angle = base_angle - HalfPI + angle_step * (float)i;
        const float next_angle = base_angle - HalfPI + angle_step * (float)(i + 1);

        const Vector2 current_point { center.x + radius * std::cos(current_angle), center.y + radius * std::sin(current_angle) };
        const Vector2 next_point { center.x + radius * std::cos(next_angle), center.y + radius * std::sin(next_angle) };

        return SectionTriangle{ center, current_point, next_point };
    }




    static std::vector<SectionTriangle> calculate_circle_section_triangles(const Vector2& center, const float radius, const uint32_t resolution = 32) noexcept
    {
        const float angle_step = calculate_circle_section_angle_step(0, 360, resolution);

        std::vector<SectionTriangle> vertices;
        vertices.reserve(resolution);

        for (size_t i = 0; i < resolution; i++)
            vertices.push_back(calculate_circle_section_triangle(center, radius, 0, angle_step, i));

        return vertices;
    }


    static SectionTriangle calculate_circle_section_triangle(const Vector2& center, const float radius, const float start_angle, const float angle_step, const size_t i)
    {
        const auto fi = (float)i;
        const float current_angle = start_angle + fi * angle_step;
        const float next_angle = (float)start_angle + (fi + 1) * angle_step;

        const Vector2 current_point = center + Vector2{ cosf(current_angle) * radius, sinf(current_angle) * radius };
        const Vector2 next_point = center + Vector2{ cosf(next_angle) * radius, sinf(next_angle) * radius };

        return SectionTriangle{ .center = center, .current = current_point, .next = next_point };
    }


    static float calculate_circle_section_angle_step(const float start_angle, const float end_angle, const uint32_t resolution = 32) noexcept
    {
        const auto angle_distance_in_rads = (float)((end_angle - start_angle) * M_PI / 180.0);
        return angle_distance_in_rads / (float)resolution;
    }




    static SectionTriangle calculate_ellipse_triangle(const Vector2& center, const float radius_x, const float radius_y, const uint32_t resolution, const size_t i) noexcept
    {
        const float angle1 = (2.0f * PI * (float)i) / (float)resolution;
        const float angle2 = (2.0f * PI * (float)(i + 1)) / (float)resolution;

        const Vector2 p1 = {
            center.x + cosf(angle1) * radius_x,
            center.y + sinf(angle1) * radius_y
        };

        const Vector2 p2 = {
            center.x + cosf(angle2) * radius_x,
            center.y + sinf(angle2) * radius_y
        };

        return SectionTriangle{ .center = center, .current = p1, .next = p2 };
    }




    static void draw_triangle(const SectionTriangle& triangle, const Color& color) noexcept
    {
        DrawTriangle(triangle.next, triangle.current, triangle.center, color);
    }


    static void draw_outline(const Vector2& start, const Vector2& end, const float thickness, const Color& color) noexcept
    {
        DrawLineEx(start, end, thickness, color);
    }


    static void draw_spline_outline(const std::vector<SectionTriangle>& triangles, const float thickness, const Color& color) noexcept
    {
        if (triangles.size() < 2)
            return;

        for (size_t i = 0; i < triangles.size(); i++)
        {
            const SectionTriangle triangle = triangles[i];
            const Vector2 last = i > 0 ? triangles[i - 1].current : triangles[triangles.size() - 1].current;
            const Vector2 next = i < triangles.size() - 1 ? triangles[i + 1].next : triangles[0].next;

            DrawSplineSegmentCatmullRom(last, triangle.current, triangle.next, next, thickness, color);
        }
    }
};




}