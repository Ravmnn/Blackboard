#pragma once

#include <blackboard/ui/components/rounded_rectangle.hpp>
#include <blackboard/ui/components/text.hpp>
#include <blackboard/ui/components/text_input_caret.hpp>




namespace bb::ui
{




class LineTextInput : public Component, public Clickable, public Focusable
{
private:
    friend class ContextComponentFactory;

    static constexpr float CaretWidth = 1;

    Text text_;
    Text placeholder_;
    std::unique_ptr<TextInputCaret> caret_;
    RoundedRectangle background_;

    Vector2 size_;
    size_t anchor_position_ = 0;
    size_t caret_position_ = 0;
    float scroll_x_ = 0;
    bool dragging_ = false;


public:
    using StateStyle = std::optional<LineTextInputStyle> LineTextInputStateStyle::*;

    LineTextInputStateStyle state_style;
    StateStyle current_style = nullptr; // Null identifies the normal state.


    LineTextInput(Vector2 position, Vector2 size, std::string placeholder = {}, const LineTextInputStateStyle& style = {}) noexcept;
    LineTextInput(Vector2 position, Vector2 size, std::string placeholder, const TextStyle& style) noexcept;


    [[nodiscard]] const std::string& text() const noexcept { return text_.text(); }
    void set_text(std::string text) noexcept; // Removes line breaks and moves the caret to the end.
    [[nodiscard]] const std::string& placeholder() const noexcept { return placeholder_.text(); }
    void set_placeholder(std::string placeholder) noexcept;

    [[nodiscard]] std::string_view selected_text() const noexcept;
    [[nodiscard]] size_t caret_position() const noexcept { return caret_position_; } // UTF-8 byte offset.
    void set_caret_position(size_t position, bool extend_selection = false) noexcept;

    [[nodiscard]] TextInputCaret& caret() noexcept { return *caret_; }
    void set_caret(std::unique_ptr<TextInputCaret> caret) noexcept; // Null restores the default caret.

    [[nodiscard]] bool is_point_over(const Vector2& point) const noexcept override;
    [[nodiscard]] bool can_receive_input() const noexcept override;


protected:
    [[nodiscard]] Vector2 intrinsic_size() const noexcept override;
    [[nodiscard]] Vector2 measure_content(Vector2 available) const noexcept override;
    [[nodiscard]] std::optional<Rectangle> draw_clip_box() const noexcept override;

    void on_focus() noexcept override;
    void on_unfocus() noexcept override;
    void on_pointer_cancelled() noexcept override;
    void update_geometry() noexcept override;
    void update_inactive() noexcept override;
    void update_self() noexcept override;
    void draw_before_content_clip() noexcept override;
    void draw_self() noexcept override;


private:
    [[nodiscard]] Rectangle text_viewport() const noexcept;
    void scroll_to_caret(float caret_x, float line_width, float viewport_width) noexcept;

    [[nodiscard]] const LineTextInputStyle& update_state_style() noexcept;
    void apply_text_style(const TextStyle& style) noexcept;

    void update_pointer(bool control, bool shift) noexcept;
    void update_keyboard(bool control, bool shift) noexcept;
    void update_keyboard_commands(bool shortcut, bool control, bool shift) noexcept;
    void move_caret(TextInputCaret::Direction direction, bool by_word, bool extend_selection) noexcept;
    void erase(TextInputCaret::Direction direction, bool by_word) noexcept;
    void replace_selection(std::string_view replacement) noexcept;

    [[nodiscard]] static std::string single_line(std::string text) noexcept;
    [[nodiscard]] static bool is_text_codepoint(int codepoint) noexcept;
    [[nodiscard]] static bool key_pressed(int key) noexcept;
};




}
