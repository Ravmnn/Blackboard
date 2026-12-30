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
    size_(size),
    state_style(style)
{
    clip = false;
    apply_text_style(style.normal);
    initialize_keybindings();
}


void LineTextInput::set_text(std::string text) noexcept
{
    text = single_line(std::move(text));
    const bool changed = text != this->text();
    text_.set_text(std::move(text));
    set_caret_position(this->text().size());
    if (changed)
        text_changed.trigger(this->text());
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
    return math::Collisions::point_inside_rounded_rectangle(point, absolute_bounding_box(), hit_radius_);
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


void LineTextInput::update_self() noexcept
{
    Clickable::update();
    apply_text_style(update_state_style());
    if (!context || !can_receive_input())
        return;

    if (context->has_input_focus(*this))
        caret_->update();

    update_pointer();
    if (has_keyboard_focus())
        update_keyboard();

    text_.selection_rectangle()->update();
}


void LineTextInput::update_pointer() noexcept
{
    const bool pressed = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    if (!captures_button(MOUSE_BUTTON_LEFT))
    {
        dragging_ = false;
        if (pressed && !context->disable_mouse_input && context->has_input_focus(*this)
            && !(keep_focus_on_outside_press && keep_focus_on_outside_press()))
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
    set_caret_position(caret_->place(text(), position, is_ctrl_down()), !pressed || is_shift_down());
}


void LineTextInput::update_keyboard() noexcept
{
    const bool shortcut = is_shortcut_down();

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


void LineTextInput::initialize_keybindings()
{
    using Direction = TextInputCaret::Direction;

    const auto can_handle_key = [this] { return has_keyboard_focus() && can_receive_input(); };
    const auto bind_shortcut = [&](const char* id, KeyboardKey key, Keybindings::Action action)
    {
        keybindings.bind(id, { .key = key, .shortcut_modifier = true }, std::move(action), false, can_handle_key);
    };
    const auto bind_editing_key = [&](const char* id, KeyboardKey key, Keybindings::Action action)
    {
        keybindings.bind(id, { .key = key, .any_modifiers = true }, std::move(action), true, can_handle_key);
    };

    bind_shortcut("text_input.select_all", KEY_A, [this] { select_all(); });
    bind_shortcut("text_input.copy", KEY_C, [this] { copy_selection(false); });
    bind_shortcut("text_input.cut", KEY_X, [this] { copy_selection(true); });
    bind_shortcut("text_input.paste", KEY_V, [this] { paste(); });
    bind_shortcut("text_input.undo", KEY_Z, [] {}); // Never apply document undo/redo while editing text.
    bind_shortcut("text_input.redo", KEY_Y, [] {});

    bind_editing_key("text_input.move_left", KEY_LEFT, [this] { move_caret(Direction::Left, is_ctrl_down(), is_shift_down()); });
    bind_editing_key("text_input.move_right", KEY_RIGHT, [this] { move_caret(Direction::Right, is_ctrl_down(), is_shift_down()); });
    bind_editing_key("text_input.move_home", KEY_HOME, [this] { set_caret_position(0, is_shift_down()); });
    bind_editing_key("text_input.move_end", KEY_END, [this] { set_caret_position(text().size(), is_shift_down()); });
    bind_editing_key("text_input.backspace", KEY_BACKSPACE, [this] { erase(Direction::Left, is_ctrl_down()); });
    bind_editing_key("text_input.delete", KEY_DELETE, [this] { erase(Direction::Right, is_ctrl_down()); });

    keybindings.bind("text_input.submit", { KEY_ENTER }, [this] { submit(); }, false, can_handle_key);
    keybindings.bind("text_input.submit_keypad", { KEY_KP_ENTER }, [this] { submit(); }, false, can_handle_key);
}


void LineTextInput::submit() noexcept
{
    update_keyboard(); // Keyboard bindings run before the component drains the character queue.
    std::string submitted_text = text();
    if (clear_on_submit)
        set_text({});

    submitted.trigger(std::move(submitted_text));
}



void LineTextInput::on_key_pressed(KeyboardKey key) noexcept
{
    reserve_printable_key(key);
}


void LineTextInput::on_key_repeated(KeyboardKey key) noexcept
{
    reserve_printable_key(key);
}


void LineTextInput::reserve_printable_key(KeyboardKey key) noexcept
{
    // Printable input (including AltGr) belongs to the character queue.
    const bool printable = (key >= KEY_SPACE && key <= KEY_GRAVE) ||
        (key >= KEY_KP_0 && key <= KEY_KP_EQUAL && key != KEY_KP_ENTER);
    if (printable && can_receive_input() && !is_shortcut_down())
        consume_key();
}




void LineTextInput::select_all() noexcept
{
    set_caret_position(0);
    set_caret_position(text().size(), true);
}


void LineTextInput::copy_selection(bool cut) noexcept
{
    const auto selection = selected_text();
    if (selection.empty())
        return;

    SetClipboardText(std::string(selection).c_str());
    if (cut)
        replace_selection({});
}


void LineTextInput::paste() noexcept
{
    const char* value = GetClipboardText();
    if (!value)
        return;

    const auto pasted = single_line(value);
    if (!pasted.empty())
        replace_selection(pasted);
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
    const bool changed = std::string_view(text()).substr(first, last - first) != replacement;
    text_.text_.replace(first, last - first, replacement);
    caret_position_ = anchor_position_ = first + replacement.size();
    caret_->reset();
    if (changed)
        text_changed.trigger(text());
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


void LineTextInput::apply_text_style(const LineTextInputStyle& style) noexcept
{
    text_.variable_font = style.text.variable_font;
    text_.font_size.set_value_immediately(style.text.font_size); // Internal labels are measured and drawn without their own update cycle.
    text_.color.set_value_immediately(style.text.color);
    text_.selection_rectangle()->style = style.text.selection;

    auto placeholder_style = style.placeholder.value_or(style.text);
    if (!style.placeholder)
        placeholder_style.color.a /= 2;

    placeholder_.variable_font = placeholder_style.variable_font;
    placeholder_.font_size.set_value_immediately(placeholder_style.font_size);
    placeholder_.color.set_value_immediately(placeholder_style.color);
}


void LineTextInput::draw_self() noexcept
{
    const float opacity = effective_opacity();
    if (opacity <= 0)
        return;

    // Inactive components can still draw without going through update_self().
    const auto& style = update_state_style();
    apply_text_style(style);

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
    auto& label = text().empty() && placeholder_.has_font_size() ? placeholder_ : text_;
    const auto layout = label.layout_text(viewport.width, TextOverflow::None);
    const float caret_x = layout.x_at_offset(caret_position_);
    scroll_to_caret(caret_x, layout.natural_width, viewport.width);
    const Vector2 origin{ viewport.x - scroll_x_, viewport.y + std::max(0.0f, viewport.height - text_.font_size) / 2 };

    if (layout.can_draw())
    {
        const float label_y = viewport.y + std::max(0.0f, viewport.height - label.font_size) / 2;
        label.draw_line(layout, layout.lines.front(), { origin.x, label_y }, anchor_position_, caret_position_, opacity);
    }

    if (context && context->has_input_focus(*this) && can_receive_input())
        caret_->draw({ origin.x + caret_x, origin.y, CaretWidth, text_.font_size }, modulate_alpha(text_.color.current, opacity));

    if (mask)
        Stencil::disable();
}
