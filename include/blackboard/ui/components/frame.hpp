#pragma once

#include <blackboard/ui/components/rounded_rectangle.hpp>




namespace bb::ui
{




template <ComponentDerived T>
class Frame : public RoundedRectangle
{
private:
    [[nodiscard]] bool can_remove_child(const Component& child) const noexcept override { return &child != &content; }


public:
    T& content; // Owned by the tree for the lifetime of the frame.


protected:
    // TODO: Frame<T> should initialize its child by itself

    explicit Frame(std::unique_ptr<T> child, const RoundedRectangleStyle& style) noexcept :
        Frame({ }, { }, std::move(child), style)
    {
        layout.emplace();
    }


    Frame(Vector2 position, Vector2 size, std::unique_ptr<T> child, const RoundedRectangleStyle& style) noexcept :
        RoundedRectangle(position, size, style),
        content(*child)
    {
        content.layout = LayoutSpec::centered();
        content.layout->width = LayoutSize::fill();
        content.layout->height = LayoutSize::fill();
        add_child(std::move(child));
    }
};




}
