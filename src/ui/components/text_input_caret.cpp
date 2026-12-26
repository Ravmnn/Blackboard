#include <blackboard/ui/components/text_input_caret.hpp>

#include <cmath>




using bb::ui::TextInputCaret;




size_t TextInputCaret::previous(const std::string& text, size_t position) noexcept
{
    while (position > 0)
        if ((text[--position] & 0xc0) != 0x80)
            break;

    return position;
}


size_t TextInputCaret::next(const std::string& text, size_t position) noexcept
{
    while (position < text.size())
        if ((text[++position] & 0xc0) != 0x80)
            break;

    return position;
}


TextInputCaret::CharacterGroup TextInputCaret::group_at(const std::string& text, size_t position) noexcept
{
    int bytes;
    const int codepoint = GetCodepointNext(text.c_str() + position, &bytes);
    if (codepoint == ' ' || codepoint == 0xa0 || codepoint == 0x1680 ||
        (codepoint >= 0x2000 && codepoint <= 0x200a) || codepoint == 0x202f || codepoint == 0x205f || codepoint == 0x3000)
        return CharacterGroup::Space;

    if (codepoint >= 0x80 || codepoint == '_' || (codepoint >= '0' && codepoint <= '9') ||
        (codepoint >= 'A' && codepoint <= 'Z') || (codepoint >= 'a' && codepoint <= 'z'))
        return CharacterGroup::Word;

    return CharacterGroup::Punctuation;
}




size_t TextInputCaret::move(const std::string& text, size_t position, Direction direction, bool by_word) const noexcept
{
    if (!by_word)
        return direction == Direction::Left ? previous(text, position) : next(text, position);

    if (direction == Direction::Left)
    {
        while (position > 0 && group_at(text, previous(text, position)) == CharacterGroup::Space)
            position = previous(text, position);

        if (position > 0)
        {
            const auto group = group_at(text, previous(text, position));
            while (position > 0 && group_at(text, previous(text, position)) == group)
                position = previous(text, position);
        }
    }
    else if (position < text.size())
    {
        const auto group = group_at(text, position);
        while (position < text.size() && group_at(text, position) == group)
            position = next(text, position);

        while (position < text.size() && group_at(text, position) == CharacterGroup::Space)
            position = next(text, position);
    }

    return position;
}


size_t TextInputCaret::place(const std::string& text, size_t position, bool by_word) const noexcept
{
    if (!by_word || position == 0 || position == text.size())
        return position;

    const auto group = group_at(text, position);
    size_t first = position;
    size_t last = position;
    size_t before = 0;
    size_t after = 0;
    for (; first > 0 && group_at(text, previous(text, first)) == group; ++before)
        first = previous(text, first);
    for (; last < text.size() && group_at(text, last) == group; ++after)
        last = next(text, last);

    return before <= after ? first : last;
}




void TextInputCaret::reset() noexcept
{
    elapsed_ = 0;
}


void TextInputCaret::update() noexcept
{
    elapsed_ = std::fmod(elapsed_ + GetFrameTime(), 1.0f);
}


void TextInputCaret::draw(Rectangle bounds, Color color) noexcept
{
    if (elapsed_ >= 0.5f)
        return;

    rectangle_.color.set_value_immediately(color); // Keep the caret synchronized with the glyphs.
    rectangle_.draw_in(bounds);
}
