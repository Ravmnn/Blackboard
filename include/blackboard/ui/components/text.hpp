#pragma once

#include <concepts>
#include <string>
#include <string_view>
#include <utility>

#include <blackboard/ui/clickable.hpp>
#include <blackboard/ui/focusable.hpp>
#include <blackboard/ui/components/component.hpp>
#include <blackboard/ui/components/text_selection_rectangle.hpp>




namespace bb::ui
{




enum class TextOverflow : std::uint8_t
{
    None,         // Draw beyond the text box; ancestor clipping still applies.
    Follow,       // Keep the suffix of each overflowing line.
    EllipseEnd,   // Keep the prefix and append three dots.
    EllipseStart, // Prepend three dots to the suffix.
    Wrap          // Prefer word boundaries; split words that do not fit.
};


class Text : public Component, public Clickable, public Focusable
{
private:
    friend class LineTextInput;

    struct Glyph
    {
        size_t byte_offset;
        int codepoint;
        double x;
    };

    struct Line
    {
        size_t first;
        size_t last;
        bool dots_before = false;
        bool dots_after = false;
    };

    struct TextLayout
    {
        Font font;
        std::vector<Glyph> glyphs; // Ends with a sentinel for the final byte offset and advance.
        std::vector<Line> lines;
        float natural_width = 0;
        float dot_advance = 0;

        [[nodiscard]] float width(size_t first, size_t last) const noexcept;
        [[nodiscard]] float dots_width() const noexcept { return 3 * dot_advance; }
        [[nodiscard]] float x_at_offset(size_t offset) const noexcept;
        [[nodiscard]] size_t hit_test(const Line& line, float x) const noexcept;
        [[nodiscard]] bool can_draw() const noexcept;
    };


    std::string text_;
    std::unique_ptr<TextSelectionRectangle> selection_rectangle_;
    size_t selection_anchor_ = 0;
    size_t selection_end_ = 0;
    bool selecting_ = false;


public:
    const VariableFont* variable_font;
    animation::ExponentialInterpolation<float> font_size;
    animation::ExponentialInterpolation<Color> color;
    TextOverflow overflow = TextOverflow::None; // Set layout to constrain the naturally sized text box.
    Alignment text_alignment = Alignment::Start; // Horizontal alignment of each line inside the padded content box.


    explicit Text(std::convertible_to<std::string> auto&& text, bool selectable = false, const TextStyle& style = {}) :
        Text(Vector2{ }, std::forward<decltype(text)>(text), selectable, style)
    {
        layout.emplace();
    }

    Text(const Vector2& position, std::string text, bool selectable = false, const TextStyle& style = {}) noexcept;


    [[nodiscard]] const std::string& text() const noexcept { return text_; }
    void set_text(std::string text) noexcept;
    void set_style(const TextStyle& style) noexcept;

    [[nodiscard]] std::string_view selected_text() const noexcept;
    void clear_selection() noexcept;
    void set_selection_rectangle(std::unique_ptr<TextSelectionRectangle> rectangle) noexcept; // Null disables selection.
    [[nodiscard]] TextSelectionRectangle* selection_rectangle() noexcept { return selection_rectangle_.get(); }

    [[nodiscard]] bool is_point_over(const Vector2& point) const noexcept override;
    [[nodiscard]] bool can_receive_input() const noexcept override;


protected:
    [[nodiscard]] Vector2 intrinsic_size() const noexcept override;
    [[nodiscard]] Vector2 measure_content(Vector2 available) const noexcept override;
    [[nodiscard]] std::optional<Rectangle> draw_clip_box() const noexcept override;

    void update_self() noexcept override;
    void on_pointer_cancelled() noexcept override;
    void on_unfocus() noexcept override;
    void draw_self() noexcept override;


private:
    [[nodiscard]] Rectangle absolute_content_box() const noexcept;
    [[nodiscard]] bool has_font_size() const noexcept;
    [[nodiscard]] float glyph_advance(Font font, int codepoint) const noexcept;
    [[nodiscard]] TextLayout layout_text(float width, TextOverflow mode) const noexcept;
    static void append_wrapped_lines(TextLayout& layout, size_t first, size_t last, float width) noexcept;
    [[nodiscard]] static Line truncate_line(const TextLayout& layout, Line line, float width, TextOverflow mode) noexcept;
    [[nodiscard]] float line_x(const TextLayout& layout, const Line& line, Rectangle bounds) const noexcept;

    [[nodiscard]] size_t hit_test(Vector2 point) const noexcept;
    void update_pointer_selection() noexcept;
    void select_all() noexcept;
    void copy_selection() const noexcept;
    void draw_selection(const TextLayout& layout, const Line& line, Vector2 position, size_t anchor, size_t caret, float opacity) noexcept;
    void draw_line(const TextLayout& layout, const Line& line, Vector2 position, size_t anchor, size_t caret, float opacity) noexcept;
    void draw_dots(const TextLayout& layout, Vector2 position, Color tint) const noexcept;
};




}
