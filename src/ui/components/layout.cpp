#include <blackboard/ui/components/layout.hpp>

#include <algorithm>
#include <cmath>




using
bb::ui::Layout,
bb::ui::LayoutSize;




Layout::Layout(Direction direction, Vector2 position, Vector2 size, Metrics metrics) noexcept :
    Component(position), direction_(direction), size_(Vector2Max({}, size)), metrics_(metrics)
{
    padding = {metrics.padding.x, metrics.padding.y, metrics.padding.x, metrics.padding.y};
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


float Layout::spacing() const noexcept
{
    return std::max(0.0f, metrics_.spacing) * scale_;
}




Vector2 Layout::measure_content(Vector2 /*available*/) const noexcept
{
    Vector2 content{};
    bool first = true;
    for (const auto& child : children())
    {
        if (!child->participates())
            continue;

        const auto size = child->desired_size_ + child->spec().margin.scaled(1).extent();
        const float gap = first ? 0 : spacing();
        content.x = direction_ == Direction::Row ? content.x + gap + size.x : std::max(content.x, size.x);
        content.y = direction_ == Direction::Column ? content.y + gap + size.y : std::max(content.y, size.y);
        first = false;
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
            child->allocate(content, metrics_.horizontal, metrics_.vertical);
}


float Layout::size_linear_children(Rectangle content) noexcept
{
    const bool row = direction_ == Direction::Row;
    const float available = row ? content.width : content.height;
    const float gap = spacing();
    float reserved = 0;
    size_t count = 0;
    size_t flexible = 0;

    // Resolve the cross axis and reserve everything except flexible lengths.
    for (const auto& child : children())
    {
        if (!child->participates())
            continue;

        const auto& rules = child->spec();
        const auto margin = rules.margin.scaled(1);
        const auto slot = margin.inset(content);
        const auto size = child->resolve_size(slot);
        if (count > 0)
            reserved += gap;
        ++count;

        reserved += row ? margin.left + margin.right : margin.top + margin.bottom;
        const auto& main = row ? rules.width : rules.height;
        if (main.policy == LayoutSize::Policy::Fill)
            ++flexible;
        else
            reserved += row ? size.x : size.y;

        child->allocation_ = Rectangle{slot.x, slot.y, size.x, size.y};
    }

    return reserved + distribute_fill(available - reserved, flexible);
}


void Layout::arrange_linear(Rectangle content) noexcept
{
    const bool row = direction_ == Direction::Row;
    const float available = row ? content.width : content.height;
    const float gap = spacing();
    const float length = size_linear_children(content);
    const auto alignment = row ? metrics_.horizontal : metrics_.vertical;
    float cursor = aligned_offset(alignment, available - length);

    for (const auto& child : children())
    {
        if (!child->participates())
            continue;

        const auto& rules = child->spec();
        const auto margin = rules.margin.scaled(1).extent();
        auto& box = *child->allocation_;
        if (row)
        {
            box.x += cursor;
            box.y += aligned_offset(rules.vertical.value_or(metrics_.vertical), content.height - margin.y - box.height);
            cursor += margin.x + box.width + gap;
        }
        else
        {
            box.x += aligned_offset(rules.horizontal.value_or(metrics_.horizontal), content.width - margin.x - box.width);
            box.y += cursor;
            cursor += margin.y + box.height + gap;
        }
    }
}


float Layout::distribute_fill(float remaining, size_t count) noexcept
{
    if (count == 0)
        return 0;

    // Redistribute the remainder among children that haven't hit a limit.
    // If the set of limited children changes, bisect the feasible interval instead.
    const bool row = direction_ == Direction::Row;
    float lower = 0;
    float upper = std::max(0.0f, remaining);
    float share = upper / (float)count;
    constexpr float Tolerance = 0.001f;
    float total = 0;
    for (int pass = 0; pass <= std::numeric_limits<float>::digits; ++pass)
    {
        total = 0;
        float limited = 0;
        size_t free_count = 0;
        for (const auto& child : children())
        {
            if (!child->participates())
                continue;

            const auto& main = row ? child->spec().width : child->spec().height;
            if (main.policy != LayoutSize::Policy::Fill)
                continue;

            auto& box = *child->allocation_;
            float& extent = row ? box.width : box.height;
            extent = main.clamp(share);
            total += extent;
            if (extent == share)
                ++free_count;
            else
                limited += extent;
        }

        if (std::abs(total - remaining) < Tolerance || upper - lower < Tolerance)
            break;

        if (total > remaining)
            upper = share;
        else
            lower = share;

        const float next = free_count ? (remaining - limited) / (float)free_count : lower;
        share = next > lower && next < upper ? next : lower + (upper - lower) / 2;
    }

    return total;
}
