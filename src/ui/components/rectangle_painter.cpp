#include <blackboard/ui/components/rectangle_painter.hpp>

#include <algorithm>

#include <blackboard/draw.hpp>
#include <blackboard/rendering/rlgl.hpp>
#include <blackboard/ui/components/component.hpp>




using bb::ui::RectanglePainter;




void RectanglePainter::draw(Rectangle bounds, const RoundedRectangleStyle& style) noexcept
{
    const auto& component = style.component;
    const float scale = component.scale * component.self_scale;
    const float opacity = std::clamp(component.opacity, 0.0f, 1.0f) * std::clamp(component.self_opacity, 0.0f, 1.0f);
    if (bounds.width <= 0 || bounds.height <= 0 || scale <= 0 || opacity <= 0)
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
    effect.color = Component::modulate_alpha(style.color, opacity);
    effect.outline_thickness = std::max(0.0f, style.outline_thickness);
    effect.outline_color = Component::modulate_alpha(style.outline_thickness > 0 ? style.outline_color : style.color, opacity);
    effect.update();
    const rendering::ScopedVisualScale transform(scale, effect.position.value * (1 - scale));
    Draw::sdf_rounded_rectangle(effect);
}
