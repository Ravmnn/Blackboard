#include <blackboard/ui/components/layout.hpp>

#include <algorithm>
#include <cmath>
#include <limits>

#include <blackboard/ui/context.hpp>




using
bb::ui::Layout,
bb::ui::Insets,
bb::ui::LayoutSize;




Layout::Layout(Direction direction, Vector2 position, Vector2 size, Metrics metrics) noexcept :
    Component(position), direction_(direction), size_(Vector2Max({}, size)), metrics(metrics)
{
    clip = false;
    clip_children = true;
}


Layout::Layout(Direction direction) noexcept :
    Layout(direction, {})
{}


Layout::Layout(Direction direction, Metrics metrics) noexcept :
    Layout(direction, {}, {}, metrics)
{
    layout.emplace();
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


Insets Layout::content_padding() const noexcept
{
    return Insets{
        padding.left + metrics.padding.x,
        padding.top + metrics.padding.y,
        padding.right + metrics.padding.x,
        padding.bottom + metrics.padding.y
    }.scaled(scale_);
}


float Layout::spacing() const noexcept
{
    return std::max(0.0f, metrics.spacing) * scale_;
}




void Layout::draw_debug() const noexcept
{
    Component::draw_debug();
    if (!show_debug_layout || (context && !context->show_debug_layout))
        return;

    const auto content = content_box();
    if (content.width <= 0 || content.height <= 0)
        return;

    const auto origin = absolute_position();
    if (direction_ == Direction::Overlay)
    {
        const auto anchor = origin + Vector2{
            content.x + aligned_offset(metrics.horizontal, content.width),
            content.y + aligned_offset(metrics.vertical, content.height)
        };
        DrawLineV(anchor - Vector2{ 5, 0 }, anchor + Vector2{ 5, 0 }, LIME);
        DrawLineV(anchor - Vector2{ 0, 5 }, anchor + Vector2{ 0, 5 }, LIME);
        return;
    }

    const bool row = direction_ == Direction::Row;
    const auto point_on_axis = [&](float offset)
    {
        return origin + (row ? Vector2{ offset, content.y + content.height / 2 }
                             : Vector2{ content.x + content.width / 2, offset });
    };
    const float start = row ? content.x : content.y;
    const float length = row ? content.width : content.height;
    DrawLineV(point_on_axis(start), point_on_axis(start + length), LIME);

    const auto tick = row ? Vector2{ 0, 5 } : Vector2{ 5, 0 };
    std::optional<float> previous_end;
    for (const auto& child : children())
    {
        if (!child->participates() || !child->allocation_)
            continue;

        // Mark gaps between layout allocations, before each child's visual offset.
        const auto& box = *child->allocation_;
        const auto margin = child->spec().margin.scaled(1);
        const float child_start = row ? box.x - margin.left : box.y - margin.top;
        if (previous_end && child_start > *previous_end)
        {
            const auto gap_start = point_on_axis(*previous_end);
            const auto gap_end = point_on_axis(child_start);
            DrawLineEx(gap_start, gap_end, 3, LIME);
            DrawLineV(gap_start - tick, gap_start + tick, LIME);
            DrawLineV(gap_end - tick, gap_end + tick, LIME);
        }

        previous_end = row ? box.x + box.width + margin.right : box.y + box.height + margin.bottom;
    }
}




Vector2 Layout::measure_content(Vector2 /*available*/) const noexcept
{
    Vector2 content{};
    size_t child_count = 0;
    for (const auto& child : children())
    {
        if (!child->participates())
            continue;

        const auto size = child->desired_size_ + child->spec().margin.scaled(1).extent();
        const float gap = child_count > 0 ? spacing() : 0;

        if (direction_ == Direction::Row)
            content.x += gap + size.x;
        else
            content.x = std::max(content.x, size.x);

        if (direction_ == Direction::Column)
            content.y += gap + size.y;
        else
            content.y = std::max(content.y, size.y);

        ++child_count;
    }

    return content;
}




void Layout::arrange() noexcept
{
    const auto content = content_box();
    if (direction_ != Direction::Overlay)
    {
        arrange_linear(content);
        return;
    }

    for (const auto& child : children())
        if (child->participates())
            child->allocate(content, metrics.horizontal, metrics.vertical);
}


float Layout::size_linear_children(Rectangle content) noexcept
{
    const bool row = direction_ == Direction::Row;
    const float available = row ? content.width : content.height;
    const float gap = spacing();
    float reserved = 0;
    bool first_child = true;
    size_t flexible_count = 0;

    for (const auto& child : children())
    {
        if (!child->participates())
            continue;

        const auto margin = child->spec().margin.scaled(1);
        const auto slot = margin.inset(content);
        const auto size = child->resolve_size(slot);
        child->allocation_ = Rectangle{slot.x, slot.y, size.x, size.y};

        if (!first_child)
            reserved += gap;
        first_child = false;

        const auto margin_size = margin.extent();
        reserved += row ? margin_size.x : margin_size.y; // Even flexible children reserve their margins.
        if (main_axis_size(*child).policy == LayoutSize::Policy::Fill)
            ++flexible_count;
        else
            reserved += row ? size.x : size.y;
    }

    return reserved + distribute_fill(available - reserved, flexible_count);
}


void Layout::arrange_linear(Rectangle content) noexcept
{
    const bool row = direction_ == Direction::Row;
    const float available = row ? content.width : content.height;
    const float gap = spacing();
    const float length = size_linear_children(content);
    const auto alignment = row ? metrics.horizontal : metrics.vertical;
    float cursor = aligned_offset(alignment, available - length);

    for (const auto& child : children())
        if (child->participates())
            cursor += place_linear_child(*child, content, cursor) + gap;
}


float Layout::place_linear_child(Component& child, Rectangle content, float offset) const noexcept
{
    const auto& rules = child.spec();
    const auto margin = rules.margin.scaled(1).extent();
    auto& box = *child.allocation_;
    if (direction_ == Direction::Row)
    {
        const auto alignment = rules.vertical.value_or(metrics.vertical);
        box.x += offset;
        box.y += aligned_offset(alignment, content.height - margin.y - box.height, rules.clamp_alignment);
        return margin.x + box.width;
    }

    const auto alignment = rules.horizontal.value_or(metrics.horizontal);
    box.x += aligned_offset(alignment, content.width - margin.x - box.width, rules.clamp_alignment);
    box.y += offset;
    return margin.y + box.height;
}




float Layout::distribute_fill(float remaining, size_t flexible_count) noexcept
{
    if (flexible_count == 0)
        return 0;

    // Redistribute the remainder among children that haven't hit a limit.
    // If the set of limited children changes, bisect the feasible interval instead.
    float lower = 0;
    float upper = std::max(0.0f, remaining);
    float share = upper / (float)flexible_count;
    constexpr float Tolerance = 0.001f;
    float total = 0;
    for (int iteration = 0; iteration <= std::numeric_limits<float>::digits; ++iteration)
    {
        const auto pass = apply_fill_share(share);
        total = pass.total;
        if (std::abs(total - remaining) < Tolerance || upper - lower < Tolerance)
            break;

        if (total > remaining)
            upper = share;
        else
            lower = share;

        const float candidate = pass.free_count > 0 ? (remaining - pass.limited_total) / (float)pass.free_count : lower;
        share = candidate > lower && candidate < upper ? candidate : lower + (upper - lower) / 2;
    }

    return total;
}


Layout::FillPass Layout::apply_fill_share(float share) noexcept
{
    FillPass pass;
    for (const auto& child : children())
    {
        if (!child->participates())
            continue;

        const auto& size = main_axis_size(*child);
        if (size.policy != LayoutSize::Policy::Fill)
            continue;

        auto& box = *child->allocation_;
        float& extent = direction_ == Direction::Row ? box.width : box.height;
        extent = size.clamp(share);
        pass.total += extent;
        if (extent == share)
            ++pass.free_count;
        else
            pass.limited_total += extent;
    }

    return pass;
}


const LayoutSize& Layout::main_axis_size(const Component& child) const noexcept
{
    const auto& rules = child.spec();
    return direction_ == Direction::Row ? rules.width : rules.height;
}
