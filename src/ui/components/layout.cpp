#include <blackboard/ui/components/layout.hpp>

#include <algorithm>
#include <cmath>




using bb::ui::Layout;




Layout::Layout(Direction direction, Vector2 position, Vector2 size, Metrics metrics) noexcept :
    Component(position), direction_(direction), size_(Vector2Max({}, size)), metrics_(metrics)
{
    clip = false;
    clip_children = true;
}


void Layout::resize(Vector2 size) noexcept
{
    size_ = Vector2Max({}, size);
}


void Layout::set_scale(float scale) noexcept
{
    if (std::isfinite(scale) && scale > 0)
        scale_ = scale;
}


Rectangle Layout::bounding_box() const noexcept
{
    return {relative_position.current.x - size_.x / 2, relative_position.current.y - size_.y / 2, size_.x, size_.y};
}




void Layout::arrange() noexcept
{
    const auto padding = Vector2Max({}, metrics_.padding) * scale_;
    const auto available = Vector2Max({}, size_ - padding * 2.0f);
    const auto origin = padding - size_ / 2.0f;

    if (direction_ == Direction::Overlay)
        arrange_overlay(origin, available);
    else
        arrange_linear(origin, available);
}


void Layout::arrange_overlay(Vector2 origin, Vector2 available) noexcept
{
    for (const auto& child : children())
    {
        if (!child->visible)
            continue;

        const auto size = child->box_size();
        const Vector2 offset{
            aligned_offset(metrics_.horizontal, available.x - size.x),
            aligned_offset(metrics_.vertical, available.y - size.y)
        };
        child->relative_position.set_value_immediately(origin + offset + size / 2.0f);
    }
}


void Layout::arrange_linear(Vector2 origin, Vector2 available) noexcept
{
    const bool row = direction_ == Direction::Row;
    const float spacing = std::max(0.0f, metrics_.spacing) * scale_;
    const float length = measure_linear_length(row, spacing);
    float cursor = row ? aligned_offset(metrics_.horizontal, available.x - length)
                       : aligned_offset(metrics_.vertical, available.y - length);

    for (const auto& child : children())
    {
        if (!child->visible)
            continue;

        const auto size = child->box_size();
        const Vector2 offset = row
            ? Vector2{cursor, aligned_offset(metrics_.vertical, available.y - size.y)}
            : Vector2{aligned_offset(metrics_.horizontal, available.x - size.x), cursor};

        child->relative_position.set_value_immediately(origin + offset + size / 2.0f);
        cursor += (row ? size.x : size.y) + spacing;
    }
}


float Layout::measure_linear_length(bool row, float spacing) const noexcept
{
    float length = 0;
    size_t count = 0;
    for (const auto& child : children())
    {
        if (!child->visible)
            continue;

        const auto size = child->box_size();
        length += row ? size.x : size.y;
        ++count;
    }

    return count > 0 ? length + spacing * (float)(count - 1) : 0;
}


float Layout::aligned_offset(Alignment alignment, float space) noexcept
{
    space = std::max(0.0f, space);
    switch (alignment)
    {
        case Alignment::Start: return 0;
        case Alignment::Center: return space / 2;
        case Alignment::End: return space;
    }

    return 0;
}
