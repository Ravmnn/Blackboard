#include <blackboard/ui/components/scroll.hpp>

#include <algorithm>
#include <limits>

#include <blackboard/ui/context.hpp>




using
bb::ui::Component,
bb::ui::Scroll,
bb::ui::ScrollBar,
bb::ui::ScrollThumb;




ScrollThumb::ScrollThumb(ScrollBar& bar, const ButtonStateStyle& style) noexcept :
    Button(style), bar_(bar)
{
    main_button().min_drag_distance = 1;
}


void ScrollThumb::update_self() noexcept
{
    Button::update_self();
    update_drag(main_button());
}


void ScrollThumb::on_drag(Vector2 position) noexcept
{
    bar_.move_thumb(position);
}




ScrollBar::ScrollBar(Scroll& scroll, bool vertical, const ScrollStyle& style) noexcept :
    RoundedRectangle(style.bar),
    Clickable(MousePositionProvider::screen()),
    scroll_(scroll),
    vertical_(vertical),
    thumb((ScrollThumb&)add_required_child(std::make_unique<ScrollThumb>(*this, style.thumb)))
{
    visible = false; // Scroll reveals the bar after measuring overflow.
    add_mouse_button_event(MOUSE_BUTTON_LEFT, mouse_position_provider, this);
}


bool ScrollBar::is_point_over(const Vector2& point) const noexcept
{
    return CheckCollisionPointRec(point, absolute_bounding_box());
}


void ScrollBar::update_self() noexcept
{
    Clickable::update();
    if ((*this)[MOUSE_BUTTON_LEFT].is_pressed())
        move_thumb(mouse_position_provider.screen_mouse_position() - thumb.box_size() / 2);
}


void ScrollBar::move_thumb(Vector2 position) noexcept
{
    if (travel_ <= 0)
        return;

    auto offset = scroll_.offset();
    const float progress = axis(position - top_left_absolute_position()) / travel_;
    (vertical_ ? offset.y : offset.x) = progress * axis(scroll_.max_offset());
    scroll_.scroll_to(offset);
}


void ScrollBar::arrange() noexcept
{
    const auto size = box_size();
    const float length = axis(size);
    const float limit = axis(scroll_.max_offset());
    // Leave room to drag even on tracks shorter than the preferred minimum.
    const float minimum = std::clamp(scroll_.min_thumb_length, 0.0f, length * 0.8f);
    const float handle = limit > 0 ? std::max(minimum, length * (length / (length + limit))) : length;
    travel_ = length - handle;
    const float start = limit > 0 ? travel_ * (axis(scroll_.offset()) / limit) : 0;

    thumb.allocation_ = vertical_
        ? Rectangle{ -size.x / 2, start - size.y / 2, size.x, handle }
        : Rectangle{ start - size.x / 2, -size.y / 2, handle, size.y };
}




class Scroll::Viewport : public Component
{
public:
    Viewport() noexcept
    {
        clip = false;
        clip_children = true;
    }


private:
    void arrange() noexcept override {} // Scroll positions the content independently of the clip.
    void draw_self() noexcept override {}
};




Scroll::Scroll(ScrollBars bars, const ScrollStyle& style) noexcept :
    Scroll({ }, { }, bars, style)
{
    layout.emplace();
}


Scroll::Scroll(Vector2 position, Vector2 size, ScrollBars bars, const ScrollStyle& style) noexcept :
    Component(position),
    Clickable(MousePositionProvider::screen()),
    size_(Vector2Max({ }, size)),
    viewport_(add_required_child(std::make_unique<Viewport>())),
    content((Layout&)viewport_.add_required_child(std::make_unique<Layout>(
        bars == ScrollBars::Horizontal ? Layout::Direction::Row : Layout::Direction::Column))),
    thickness(style.thickness),
    min_thumb_length(style.min_thumb_length)
{
    clip = false;
    clip_children = true;
    if ((unsigned)bars & (unsigned)ScrollBars::Vertical)
        vertical_ = (ScrollBar*)&add_required_child(std::make_unique<ScrollBar>(*this, true, style));
    if ((unsigned)bars & (unsigned)ScrollBars::Horizontal)
        horizontal_ = (ScrollBar*)&add_required_child(std::make_unique<ScrollBar>(*this, false, style));
}


Component& Scroll::add_child(std::unique_ptr<Component> child) noexcept
{
    return content.add_child(std::move(child));
}


Vector2 Scroll::gutters(Vector2 room, Vector2 extent) const noexcept
{
    const float width = std::clamp(thickness, 0.0f, room.x);
    const float height = std::clamp(thickness, 0.0f, room.y);
    const float allowed_overflow = std::max(0.0f, tolerance);

    // Test without gutters first, then account for one bar causing overflow on the other axis.
    bool show_vertical = vertical_ && extent.y - room.y > allowed_overflow;
    const float horizontal_room = room.x - (show_vertical ? width : 0);
    const bool show_horizontal = horizontal_ && extent.x - horizontal_room > allowed_overflow;
    if (show_horizontal)
        show_vertical = vertical_ && extent.y - (room.y - height) > allowed_overflow;

    return { show_vertical ? width : 0, show_horizontal ? height : 0 };
}


Vector2 Scroll::content_measure_limit(Vector2 room) const noexcept
{
    // Keep wrapping constrained on the fixed axis, but measure the full scrollable extent.
    const float unlimited = std::numeric_limits<float>::infinity();
    return { horizontal_ ? unlimited : room.x, vertical_ ? unlimited : room.y };
}


Vector2 Scroll::child_measure_limit(Vector2 available) const noexcept
{
    measured_content_limit_ = content_measure_limit(available);
    return measured_content_limit_;
}


Vector2 Scroll::measure_content(Vector2 available) const noexcept
{
    if (!content.participates())
        return { };

    const auto extent = content.desired_size();
    return Vector2Min(available, extent + gutters(available, extent));
}


void Scroll::arrange() noexcept
{
    const auto box = content_box();
    const Vector2 size{ box.width, box.height };
    const auto measure_at = [this](Vector2 room)
    {
        const auto limit = content_measure_limit(room);
        if (limit.x != measured_content_limit_.x || limit.y != measured_content_limit_.y)
        {
            content.measure(limit, false);
            measured_content_limit_ = limit;
        }
    };

    // Wrapping can change at the allocated size and again when a gutter narrows the viewport.
    measure_at(size);
    const auto reserved = content.participates() ? gutters(size, content.desired_size()) : Vector2{ };
    const auto room = size - reserved;
    measure_at(room);

    max_offset_ = content.participates() ? Vector2Max({ }, content.desired_size() - room) : Vector2{ };
    if (!horizontal_)
        max_offset_.x = 0;
    if (!vertical_)
        max_offset_.y = 0;

    viewport_.allocation_ = { box.x, box.y, room.x, room.y };
    if (vertical_)
    {
        vertical_->visible = max_offset_.y > 0 && reserved.x > 0 && room.y > 0;
        if (vertical_->visible)
            vertical_->allocation_ = { box.x + room.x, box.y, reserved.x, room.y };
    }
    if (horizontal_)
    {
        horizontal_->visible = max_offset_.x > 0 && reserved.y > 0 && room.x > 0;
        if (horizontal_->visible)
            horizontal_->allocation_ = { box.x, box.y + room.y, room.x, reserved.y };
    }

    offset_ = Vector2Min(offset_, max_offset_);
    const auto extent = room + max_offset_;
    content.allocation_ = { -room.x / 2 - offset_.x, -room.y / 2 - offset_.y, extent.x, extent.y };
}




bool Scroll::is_point_over(const Vector2& point) const noexcept
{
    return CheckCollisionPointRec(point, absolute_bounding_box());
}


void Scroll::scroll_to(Vector2 offset) noexcept
{
    offset = Vector2Min(max_offset_, Vector2Max({ }, offset));
    if (offset.x == offset_.x && offset.y == offset_.y)
        return;

    offset_ = offset;
    if (context)
        context->request_layout_refresh();
}


bool Scroll::on_mouse_wheel(Vector2 wheel) noexcept
{
    if (!can_receive_input())
        return false;

    if (horizontal_ && (max_offset_.y == 0 || IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT)))
    {
        if (wheel.x == 0)
            wheel.x = wheel.y;
        wheel.y = 0;
    }

    const auto previous = offset_;
    scroll_to(offset_ - wheel * wheel_step);
    return previous.x != offset_.x || previous.y != offset_.y;
}
