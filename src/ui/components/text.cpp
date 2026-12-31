#include <blackboard/ui/components/text.hpp>

#include <algorithm>
#include <cmath>
#include <limits>

#include <blackboard/rendering/stencil.hpp>
#include <blackboard/ui/context.hpp>
#include <blackboard/ui/variable_font.hpp>




using bb::rendering::Stencil, bb::ui::Text, bb::ui::TextOverflow;




Text::Text(const Vector2& position, std::string text, bool selectable, const TextStyle& style) noexcept :
    Component(position),
    Clickable(MousePositionProvider::screen()),

    text_(std::move(text)),
    variable_font(style.variable_font),
    font_size(style.font_size),
    color(style.color)
{
    Component::set_style(style.component);
    clip = false; // Text reads its ancestors' stencil without adding a mask of its own.
    register_animation(font_size);
    register_animation(color);

    if (selectable)
        selection_rectangle_ = std::make_unique<TextSelectionRectangle>(style.selection);

    const auto can_handle_shortcut = [this] { return has_keyboard_focus() && can_receive_input() && has_font_size(); };
    keybindings.bind("text.select_all", { .key = KEY_A, .shortcut_modifier = true }, [this] { select_all(); }, false, can_handle_shortcut);
    keybindings.bind("text.copy", { .key = KEY_C, .shortcut_modifier = true }, [this] { copy_selection(); }, false, can_handle_shortcut);
}




void Text::set_text(std::string text) noexcept
{
    if (text_ == text)
        return;

    text_ = std::move(text);
    clear_selection();
}


void Text::set_style(const TextStyle& style) noexcept
{
    Component::set_style(style.component);
    // An inactive parent skips animation updates for its children during layout.
    const bool animate = accepts_interaction();
    const auto apply = [animate](auto& property, const auto& value) noexcept
    {
        if (animate && property.speed > 0)
            property = value;
        else
            property.set_value_immediately(value);
    };

    variable_font = style.variable_font;
    apply(font_size, style.font_size);
    apply(color, style.color);
    if (selection_rectangle_)
        selection_rectangle_->style = style.selection;
}


std::string_view Text::selected_text() const noexcept
{
    const auto [first, last] = std::minmax(selection_anchor_, selection_end_);
    return std::string_view(text_).substr(first, last - first);
}


void Text::clear_selection() noexcept
{
    selection_anchor_ = selection_end_ = 0;
    selecting_ = false;
}


void Text::set_selection_rectangle(std::unique_ptr<TextSelectionRectangle> rectangle) noexcept
{
    selection_rectangle_ = std::move(rectangle);
    if (!selection_rectangle_)
    {
        clear_selection();
        if (context && context->component_with_focus() == this)
            context->set_focus_to(nullptr);
    }
}




Rectangle Text::absolute_content_box() const noexcept
{
    return content_padding().inset(absolute_bounding_box());
}


Vector2 Text::intrinsic_size() const noexcept
{
    return measure_content({std::numeric_limits<float>::infinity(), 0}) + content_padding().extent();
}


Vector2 Text::measure_content(Vector2 available) const noexcept
{
    if (!has_font_size())
        return {};

    const bool wrap = overflow == TextOverflow::Wrap;
    const auto layout = layout_text(available.x, wrap ? TextOverflow::Wrap : TextOverflow::None);
    const float width = wrap ? std::min(layout.natural_width, available.x) : layout.natural_width;
    return { width, (float)layout.lines.size() * font_size };
}


std::optional<Rectangle> Text::draw_clip_box() const noexcept
{
    if (overflow == TextOverflow::None)
        return std::nullopt;

    return absolute_content_box();
}




bool Text::has_font_size() const noexcept
{
    return std::isfinite(font_size) && font_size > 0;
}


bool Text::TextLayout::can_draw() const noexcept
{
    return font.texture.id && font.baseSize > 0 && font.glyphs && font.recs;
}


float Text::TextLayout::width(size_t first, size_t last) const noexcept
{
    return (float)(glyphs[last].x - glyphs[first].x);
}


float Text::TextLayout::x_at_offset(size_t offset) const noexcept
{
    return (float)std::ranges::lower_bound(glyphs, offset, {}, &Glyph::byte_offset)->x;
}


size_t Text::TextLayout::hit_test(const Line& line, float x) const noexcept
{
    if (line.dots_before)
        x -= dots_width();

    for (size_t i = line.first; i < line.last; ++i)
    {
        const float midpoint = width(line.first, i) + width(i, i + 1) / 2;
        if (x < midpoint)
            return glyphs[i].byte_offset;
    }

    return glyphs[line.last].byte_offset;
}




float Text::glyph_advance(Font font, int codepoint) const noexcept
{
    if (codepoint == '\n' || font.baseSize <= 0 || font.glyphCount <= 0 || !font.glyphs || !font.recs)
        return 0;

    const int index = GetGlyphIndex(font, codepoint == '\t' ? ' ' : codepoint);
    const auto& glyph = font.glyphs[index];
    const float advance = glyph.advanceX ? (float)glyph.advanceX : font.recs[index].width;
    return std::max(0.0f, advance) * (font_size / (float)font.baseSize) * (float)(codepoint == '\t' ? 4 : 1);
}


Text::TextLayout Text::layout_text(float width, TextOverflow mode) const noexcept
{
    TextLayout layout{.font = variable_font ? variable_font->font_for_size(font_size) : GetFontDefault()};
    double x = 0;
    for (size_t offset = 0; offset < text_.size();)
    {
        int bytes = 1;
        int codepoint = text_[offset] == '\0' ? '?' : GetCodepointNext(text_.c_str() + offset, &bytes);
        if (codepoint == '\r')
        {
            codepoint = '\n';
            if (text_[offset + 1] == '\n')
                ++bytes;
        }

        layout.glyphs.push_back({offset, codepoint, x});
        x += glyph_advance(layout.font, codepoint);
        offset += (size_t)bytes;
    }
    layout.glyphs.push_back({text_.size(), 0, x});
    if (mode == TextOverflow::EllipseStart || mode == TextOverflow::EllipseEnd)
        layout.dot_advance = glyph_advance(layout.font, '.');

    size_t first = 0;
    for (size_t end = 0; end < layout.glyphs.size(); ++end)
    {
        const int codepoint = layout.glyphs[end].codepoint;
        if (codepoint != '\n' && codepoint != 0)
            continue;

        layout.natural_width = std::max(layout.natural_width, layout.width(first, end));
        if (mode == TextOverflow::Wrap)
            append_wrapped_lines(layout, first, end, width);
        else
            layout.lines.push_back(truncate_line(layout, {first, end}, width, mode));
        first = end + 1;
    }
    return layout;
}


void Text::append_wrapped_lines(TextLayout& layout, size_t first, size_t last, float width) noexcept
{
    do // Empty logical lines still occupy one row.
    {
        size_t end = first;
        size_t word_break = first;
        for (; end < last; ++end)
        {
            const int codepoint = layout.glyphs[end].codepoint;
            const bool whitespace = codepoint == ' ' || codepoint == '\t';
            // Keep trailing whitespace on the preceding line, including its source offsets.
            if (layout.width(first, end + 1) > width && end > first && !whitespace)
            {
                if (word_break > first)
                    end = word_break;
                break;
            }

            if (whitespace)
                word_break = end + 1;
        }

        layout.lines.push_back({ first, end });
        first = end;
    } while (first < last);
}


Text::Line Text::truncate_line(const TextLayout& layout, Line line, float width, TextOverflow mode) noexcept
{
    if (mode == TextOverflow::None || layout.width(line.first, line.last) <= width)
        return line;

    const float room = width - layout.dots_width();
    if (mode == TextOverflow::EllipseEnd)
    {
        while (line.last > line.first && layout.width(line.first, line.last) > room)
            --line.last;
        line.dots_after = room >= 0;
    }
    else
    {
        while (line.first < line.last && layout.width(line.first, line.last) > room)
            ++line.first;
        line.dots_before = mode == TextOverflow::EllipseStart && room >= 0;
    }
    return line;
}


float Text::line_x(const TextLayout& layout, const Line& line, Rectangle bounds) const noexcept
{
    const float dots_width = line.dots_before || line.dots_after ? layout.dots_width() : 0;
    const float line_width = layout.width(line.first, line.last) + dots_width;
    return bounds.x + aligned_offset(text_alignment, bounds.width - line_width);
}




bool Text::is_point_over(const Vector2& point) const noexcept
{
    return CheckCollisionPointRec(point, absolute_content_box());
}


bool Text::can_receive_input() const noexcept
{
    return selection_rectangle_ && visible && Clickable::can_receive_input();
}


size_t Text::hit_test(Vector2 point) const noexcept
{
    const auto bounds = absolute_content_box();
    const auto layout = layout_text(bounds.width, overflow);
    const float row = std::floor((point.y - bounds.y) / font_size);
    const auto& line = layout.lines[(size_t)std::clamp(row, 0.0f, (float)(layout.lines.size() - 1))];
    return layout.hit_test(line, point.x - line_x(layout, line, bounds));
}


void Text::update_self() noexcept
{
    Clickable::update();
    if (!selection_rectangle_ || !can_receive_input())
        return;

    selection_rectangle_->update();
    if (!has_font_size())
        return;

    update_pointer_selection();
}


void Text::update_pointer_selection() noexcept
{
    if (!captures_button(MOUSE_BUTTON_LEFT))
        return;

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && context)
    {
        context->set_focus_to(this);
        if (!can_receive_input() || !is_focused())
            return;

        selecting_ = true;
        selection_end_ = hit_test(mouse_position_provider.mouse_position());
        if (!is_shift_down())
            selection_anchor_ = selection_end_;
        return;
    }

    const bool released = IsMouseButtonReleased(MOUSE_BUTTON_LEFT);
    if (selecting_ && (released || IsMouseButtonDown(MOUSE_BUTTON_LEFT)))
    {
        selection_end_ = hit_test(mouse_position_provider.mouse_position());
        selecting_ = !released;
    }
}


void Text::select_all() noexcept
{
    selection_anchor_ = 0;
    selection_end_ = text_.size();
    selecting_ = false;
}


void Text::copy_selection() const noexcept
{
    if (const auto selection = selected_text(); !selection.empty())
        SetClipboardText(std::string(selection).c_str());
}


void Text::on_pointer_cancelled() noexcept
{
    selecting_ = false;
}


void Text::on_unfocus() noexcept
{
    clear_selection();
}




void Text::draw_self() noexcept
{
    const float opacity = effective_opacity();
    if (opacity <= 0 || !has_font_size())
        return;

    const auto bounds = absolute_content_box();
    const auto layout = layout_text(bounds.width, overflow);
    if (!layout.can_draw())
        return;

    const auto mask = stencil_id();
    if (mask)
    {
        Stencil::enable();
        Stencil::begin_mask(GL_LEQUAL, mask);
    }

    float y = bounds.y;
    for (const auto& line : layout.lines)
    {
        if (overflow != TextOverflow::None && y >= bounds.y + bounds.height)
            break;

        draw_line(layout, line, { line_x(layout, line, bounds), y }, selection_anchor_, selection_end_, opacity);
        y += font_size;
    }

    if (mask)
        Stencil::disable();
}


void Text::draw_selection(const TextLayout& layout, const Line& line, Vector2 position, size_t anchor, size_t caret, float opacity) noexcept
{
    if (!selection_rectangle_ || anchor == caret)
        return;

    const auto [first, last] = std::minmax(anchor, caret);
    const auto begin = layout.glyphs.begin() + (ptrdiff_t)line.first;
    const auto end = layout.glyphs.begin() + (ptrdiff_t)line.last;
    const auto offset = &Glyph::byte_offset;

    const auto start_glyph = std::ranges::lower_bound(begin, end, first, {}, offset);
    const auto end_glyph = std::ranges::lower_bound(start_glyph, end, last, {}, offset);
    const bool selects_newline = end->codepoint == '\n' && first <= end->byte_offset && last > end->byte_offset;
    const float start_x = (float)(start_glyph->x - begin->x);
    const float newline_width = selects_newline ? font_size / 4 : 0;
    const float width = (float)(end_glyph->x - start_glyph->x) + newline_width;
    if (width > 0)
        selection_rectangle_->draw({ position.x + start_x, position.y, width, font_size }, opacity);
}


void Text::draw_line(const TextLayout& layout, const Line& line, Vector2 position, size_t anchor, size_t caret, float opacity) noexcept
{
    const float leading_dots_width = line.dots_before ? layout.dots_width() : 0;
    const Vector2 glyph_origin{ position.x + leading_dots_width, position.y };
    draw_selection(layout, line, glyph_origin, anchor, caret, opacity);

    const auto tint = modulate_alpha(color.current, opacity);
    if (tint.a == 0)
        return;

    if (line.dots_before)
        draw_dots(layout, position, tint);

    for (size_t i = line.first; i < line.last; ++i)
    {
        const int codepoint = layout.glyphs[i].codepoint;
        if (codepoint == ' ' || codepoint == '\t')
            continue;

        const Vector2 glyph_position{ glyph_origin.x + layout.width(line.first, i), glyph_origin.y };
        DrawTextCodepoint(layout.font, codepoint, glyph_position, font_size, tint);
    }

    if (line.dots_after)
        draw_dots(layout, { glyph_origin.x + layout.width(line.first, line.last), glyph_origin.y }, tint);
}


void Text::draw_dots(const TextLayout& layout, Vector2 position, Color tint) const noexcept
{
    for (int i = 0; i < 3; ++i)
    {
        DrawTextCodepoint(layout.font, '.', position, font_size, tint);
        position.x += layout.dot_advance;
    }
}
