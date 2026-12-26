#include <blackboard/ui/components/rectangle_painter.hpp>

#include <algorithm>

#include <blackboard/draw.hpp>




using bb::ui::RectanglePainter;




void RectanglePainter::draw(Rectangle bounds, const RoundedRectangleStyle& style) noexcept
{
    if (bounds.width <= 0 || bounds.height <= 0)
        return;
    if (style.color.a == 0 && (style.outline_thickness <= 0 || style.outline_color.a == 0))
        return;

    if (!effect_)
        effect_.emplace(); // The graphics context is only required when drawing.

    const float half_extent = std::min(bounds.width, bounds.height) / 2;
    const float antialiasing = style.radius > 0 ? std::min(1.0f, half_extent / 2) : 0.0f;
    auto& effect = *effect_;
    effect.position = Vector2{ bounds.x + bounds.width / 2, bounds.y + bounds.height / 2 };
    effect.size = Vector2{ bounds.width, bounds.height };
    effect.radius = std::clamp(style.radius, 0.0f, half_extent - antialiasing);
    effect.antialiasing = antialiasing;
    effect.color = style.color;
    effect.outline_thickness = std::max(0.0f, style.outline_thickness);
    effect.outline_color = style.outline_thickness > 0 ? style.outline_color : style.color;
    effect.update();
    Draw::sdf_rounded_rectangle(effect);
}
