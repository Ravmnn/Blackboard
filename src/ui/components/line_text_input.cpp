#include <blackboard/ui/components/line_text_input.hpp>

#include <algorithm>

#include <blackboard/math/collisions.hpp>
#include <blackboard/rendering/stencil.hpp>
#include <blackboard/ui/context.hpp>




using bb::rendering::Stencil, bb::ui::LineTextInput, bb::ui::TextInputCaret;




LineTextInput::LineTextInput(Vector2 position, Vector2 size, std::string placeholder, const TextStyle& style) noexcept
    : LineTextInput(position, size, std::move(placeholder), LineTextInputStateStyle{ .normal = { .text = style } })
{
}


LineTextInput::LineTextInput(Vector2 position, Vector2 size, std::string placeholder, const LineTextInputStateStyle& style) noexcept :
    Component(position),
    Clickable(MousePositionProvider::screen()),

    text_({}, {}, true, style.normal.text),
    placeholder_({}, single_line(std::move(placeholder)), false, style.normal.text),
    caret_(std::make_unique<TextInputCaret>()),
    background_({}, {}, style.normal.background),
    size_(size),
    state_style(style)
{
    clip = false;
    apply_text_style(style.normal.text);
}


void LineTextInput::set_text(std::string text) noexcept
{
    text_.set_text(single_line(std::move(text)));
    set_caret_position(this->text().size());
}


void LineTextInput::set_placeholder(std::string placeholder) noexcept
{
    placeholder_.set_text(single_line(std::move(placeholder)));
}


std::string_view LineTextInput::selected_text() const noexcept
{
    const auto [first, last] = std::minmax(anchor_position_, caret_position_);
    return std::string_view(text()).substr(first, last - first);
}


void LineTextInput::set_caret_position(size_t position, bool extend_selection) noexcept
{
    position = std::min(position, text().size());
    while (position > 0 && (text()[position] & 0xc0) == 0x80)
        --position;

    if (position != caret_position_ || (!extend_selection && anchor_position_ != position))
        caret_->reset();

    caret_position_ = position;
    if (!extend_selection)
        anchor_position_ = position;
}


void LineTextInput::set_caret(std::unique_ptr<TextInputCaret> caret) noexcept
{
    caret_ = caret ? std::move(caret) : std::make_unique<TextInputCaret>();
    caret_->reset();
}




Vector2 LineTextInput::intrinsic_size() const noexcept
{
    return size_;
}


Vector2 LineTextInput::measure_content(Vector2 /*available*/) const noexcept
{
    return Vector2Max({}, size_ - content_padding().extent());
}


Rectangle LineTextInput::text_viewport() const noexcept
{
    return content_padding().inset(absolute_bounding_box());
}


std::optional<Rectangle> LineTextInput::draw_clip_box() const noexcept
{
    return text_viewport();
}


bool LineTextInput::is_point_over(const Vector2& point) const noexcept
{
    // Keep the hit area stable when hover changes the visual style.
    return math::Collisions::point_inside_rounded_rectangle(point, absolute_bounding_box(), state_style.normal.background.radius);
}


bool LineTextInput::can_receive_input() const noexcept
{
    return visible && Clickable::can_receive_input();
}




void LineTextInput::on_focus() noexcept
{
    caret_->reset();
}


void LineTextInput::on_unfocus() noexcept
{
    dragging_ = false;
    anchor_position_ = caret_position_;
}


void LineTextInput::on_pointer_cancelled() noexcept
{
    dragging_ = false;
}


void LineTextInput::update_geometry() noexcept
{
    Component::update_geometry();
    background_.set_style(update_state_style().background);
    background_.update();
}


void LineTextInput::update_inactive() noexcept
{
    background_.set_style(update_state_style().background);
    background_.update();
}


void LineTextInput::update_self() noexcept
{
    Clickable::update();
    apply_text_style(update_state_style().text);
    if (!context || !can_receive_input() || !IsWindowFocused())
        return;

    const bool control = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);
    const bool shift = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);
    if (is_focused())
        caret_->update();

    update_pointer(control, shift);
    if (context->has_keyboard_focus(*this))
        update_keyboard(control, shift);

    text_.selection_rectangle()->update();
}


void LineTextInput::update_pointer(bool control, bool shift) noexcept
{
    const bool pressed = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    if (!captures_button(MOUSE_BUTTON_LEFT))
    {
        dragging_ = false;
        if (pressed && !context->disable_mouse_input && context->component_with_focus() == this)
            context->set_focus_to(nullptr);
        return;
    }

    if (pressed)
    {
        context->set_focus_to(this);
        dragging_ = is_focused() && accepts_interaction() && can_receive_input();
        if (dragging_)
            caret_->reset();
    }

    if (!dragging_)
        return;

    dragging_ = !IsMouseButtonReleased(MOUSE_BUTTON_LEFT);
    if (!text_.has_font_size())
        return;

    const auto viewport = text_viewport();
    const auto layout = text_.layout_text(viewport.width, TextOverflow::None);
    scroll_to_caret(layout.x_at_offset(caret_position_), layout.natural_width, viewport.width);
    const auto point = mouse_position_provider.mouse_position();
    const size_t position = layout.hit_test(layout.lines.front(), point.x - viewport.x + scroll_x_);
    set_caret_position(caret_->place(text(), position, control), !pressed || shift);
}


void LineTextInput::update_keyboard(bool control, bool shift) noexcept
{
    const bool super = IsKeyDown(KEY_LEFT_SUPER) || IsKeyDown(KEY_RIGHT_SUPER);
    const bool alt = IsKeyDown(KEY_LEFT_ALT) || IsKeyDown(KEY_RIGHT_ALT);
    const bool shortcut = super || (control && !alt); // Leave AltGr available for text entry.
    update_keyboard_commands(shortcut, control, shift);

    std::string typed;
    // Drain the queue even on shortcut frames, without inserting shortcut characters.
    for (int codepoint = GetCharPressed(); codepoint != 0; codepoint = GetCharPressed())
    {
        if (shortcut || !is_text_codepoint(codepoint))
            continue;

        int size;
        const char* encoded = CodepointToUTF8(codepoint, &size);
        typed.append(encoded, (size_t)size);
    }

    if (!typed.empty())
        replace_selection(typed);
}


void LineTextInput::update_keyboard_commands(bool shortcut, bool control, bool shift) noexcept
{
    using Direction = TextInputCaret::Direction;

    if (shortcut && IsKeyPressed(KEY_A))
    {
        set_caret_position(0);
        set_caret_position(text().size(), true);
    }
    else if (shortcut && (IsKeyPressed(KEY_C) || IsKeyPressed(KEY_X)))
    {
        const auto selection = selected_text();
        if (selection.empty())
            return;

        SetClipboardText(std::string(selection).c_str());
        if (IsKeyPressed(KEY_X))
            replace_selection({});
    }
    else if (shortcut && IsKeyPressed(KEY_V))
    {
        const char* value = GetClipboardText();
        if (!value)
            return;

        const auto pasted = single_line(value);
        if (!pasted.empty())
            replace_selection(pasted);
    }
    else if (key_pressed(KEY_LEFT))
        move_caret(Direction::Left, control, shift);
    else if (key_pressed(KEY_RIGHT))
        move_caret(Direction::Right, control, shift);
    else if (key_pressed(KEY_HOME))
        set_caret_position(0, shift);
    else if (key_pressed(KEY_END))
        set_caret_position(text().size(), shift);
    else if (key_pressed(KEY_BACKSPACE))
        erase(Direction::Left, control);
    else if (key_pressed(KEY_DELETE))
        erase(Direction::Right, control);
}


void LineTextInput::move_caret(TextInputCaret::Direction direction, bool by_word, bool extend_selection) noexcept
{
    if (!extend_selection && !by_word && anchor_position_ != caret_position_)
    {
        const auto [first, last] = std::minmax(anchor_position_, caret_position_);
        set_caret_position(direction == TextInputCaret::Direction::Left ? first : last);
        return;
    }

    set_caret_position(caret_->move(text(), caret_position_, direction, by_word), extend_selection);
}


void LineTextInput::erase(TextInputCaret::Direction direction, bool by_word) noexcept
{
    if (anchor_position_ == caret_position_)
        move_caret(direction, by_word, true);

    if (anchor_position_ != caret_position_)
        replace_selection({});
}


void LineTextInput::replace_selection(std::string_view replacement) noexcept
{
    const auto [first, last] = std::minmax(anchor_position_, caret_position_);
    text_.text_.replace(first, last - first, replacement);
    caret_position_ = anchor_position_ = first + replacement.size();
    caret_->reset();
}




std::string LineTextInput::single_line(std::string text) noexcept
{
    size_t length = 0;
    for (size_t offset = 0; offset < text.size();)
    {
        const char* start = text.data() + offset;
        int bytes;
        const int codepoint = GetCodepointNext(start, &bytes);
        offset += (size_t)bytes;
        if (!is_text_codepoint(codepoint))
            continue;

        if (codepoint == '?')
        {
            text[length++] = '?'; // Raylib also returns '?' for invalid UTF-8.
            continue;
        }

        std::char_traits<char>::move(text.data() + length, start, (size_t)bytes);
        length += (size_t)bytes;
    }
    text.resize(length);
    return text;
}


bool LineTextInput::is_text_codepoint(int codepoint) noexcept
{
    return codepoint >= ' ' && (codepoint < 0x7f || codepoint > 0x9f) &&
        codepoint != 0x2028 && codepoint != 0x2029 &&
        (codepoint < 0xd800 || codepoint > 0xdfff) && codepoint <= 0x10ffff;
}


bool LineTextInput::key_pressed(int key) noexcept
{
    return IsKeyPressed(key) || IsKeyPressedRepeat(key);
}




void LineTextInput::scroll_to_caret(float caret_x, float line_width, float viewport_width) noexcept
{
    const float room = std::max(0.0f, viewport_width - CaretWidth);
    const float limit = std::max(0.0f, line_width - room);
    scroll_x_ = std::clamp(scroll_x_, std::max(0.0f, caret_x - room), std::min(caret_x, limit));
}


const bb::ui::LineTextInputStyle& LineTextInput::update_state_style() noexcept
{
    if (!accepts_interaction() || !can_receive_input())
        current_style = state_style.disabled ? &LineTextInputStateStyle::disabled : nullptr;
    else if (state_style.pressed && captures_button(MOUSE_BUTTON_LEFT) && IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        current_style = &LineTextInputStateStyle::pressed;
    else if (state_style.focused && is_focused())
        current_style = &LineTextInputStateStyle::focused;
    else if (state_style.hovered && is_hover())
        current_style = &LineTextInputStateStyle::hovered;
    else
        current_style = nullptr;

    return current_style ? *(state_style.*current_style) : state_style.normal;
}


void LineTextInput::apply_text_style(const TextStyle& style) noexcept
{
    text_.font = placeholder_.font = style.font;
    text_.font_size.set_value_immediately(style.font_size); // Internal labels are measured and drawn without their own update cycle.
    placeholder_.font_size.set_value_immediately(style.font_size);
    text_.color.set_value_immediately(style.color);
    auto placeholder_color = style.color;
    placeholder_color.a /= 2;
    placeholder_.color.set_value_immediately(placeholder_color);
    text_.selection_rectangle()->style = style.selection;
}


void LineTextInput::draw_before_content_clip() noexcept
{
    background_.set_style(update_state_style().background);
    const auto mask = stencil_id();
    if (mask)
    {
        Stencil::enable();
        Stencil::begin_mask(GL_LEQUAL, mask);
    }

    background_.draw_in(absolute_bounding_box());

    if (mask)
        Stencil::disable();
}


void LineTextInput::draw_self() noexcept
{
    // Inactive components can still draw without going through update_self().
    const auto& style = update_state_style();
    apply_text_style(style.text);

    const auto mask = stencil_id();
    if (mask)
    {
        Stencil::enable();
        Stencil::begin_mask(GL_LEQUAL, mask);
    }

    if (!text_.has_font_size())
    {
        if (mask)
            Stencil::disable();
        return;
    }

    const auto viewport = text_viewport();
    auto& label = text().empty() ? placeholder_ : text_;
    const auto layout = label.layout_text(viewport.width, TextOverflow::None);
    const float caret_x = layout.x_at_offset(caret_position_);
    scroll_to_caret(caret_x, layout.natural_width, viewport.width);
    const Vector2 origin{ viewport.x - scroll_x_, viewport.y + std::max(0.0f, viewport.height - text_.font_size) / 2 };

    if (layout.can_draw())
        label.draw_line(layout, layout.lines.front(), origin, anchor_position_, caret_position_);

    if (is_focused() && accepts_interaction() && can_receive_input() && IsWindowFocused())
        caret_->draw({ origin.x + caret_x, origin.y, CaretWidth, text_.font_size }, text_.color);

    if (mask)
        Stencil::disable();
}
