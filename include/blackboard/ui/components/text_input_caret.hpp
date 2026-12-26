#pragma once

#include <cstddef>

#include <string>

#include <blackboard/ui/components/rounded_rectangle.hpp>




namespace bb::ui
{




class TextInputCaret
{
private:
    enum class CharacterGroup { Space, Word, Punctuation };

    float elapsed_ = 0;
    RoundedRectangle rectangle_{ {}, {} };


public:
    enum class Direction { Left, Right };

    virtual ~TextInputCaret() = default;


    // Positions are UTF-8 byte offsets at codepoint boundaries. place() receives the hit-tested offset.
    [[nodiscard]] virtual size_t move(const std::string& text, size_t position, Direction direction, bool by_word) const noexcept;
    [[nodiscard]] virtual size_t place(const std::string& text, size_t position, bool by_word) const noexcept;

    virtual void reset() noexcept; // On focus, editing or a change in caret position.
    virtual void update() noexcept;
    virtual void draw(Rectangle bounds, Color color) noexcept;


private:
    [[nodiscard]] static size_t previous(const std::string& text, size_t position) noexcept;
    [[nodiscard]] static size_t next(const std::string& text, size_t position) noexcept;
    [[nodiscard]] static CharacterGroup group_at(const std::string& text, size_t position) noexcept;
};




}
