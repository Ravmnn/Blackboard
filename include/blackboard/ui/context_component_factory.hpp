#pragma once

#include <blackboard/ui/components/panel.hpp>
#include <blackboard/ui/components/button.hpp>




namespace bb::ui
{




class Context;

class Shape;
class RoundedRectangle;
class Text;


class ContextComponentFactory
{
public:
    const Context& context;


    explicit ContextComponentFactory(const Context& context) : context(context) {}


    [[nodiscard]] std::unique_ptr<Panel> create_panel(Layout::Direction direction, Vector2 position, Vector2 size, Layout::Metrics metrics) const noexcept;
    [[nodiscard]] std::unique_ptr<Panel> create_panel(Layout::Direction direction, Layout::Metrics metrics = {}) const noexcept;

    [[nodiscard]] std::unique_ptr<Button> create_button(const Vector2& position, const Vector2& size) const noexcept;

    // TODO: finish for texts and line input


private:
    void initialize_component_animation(Component& component) const noexcept;
    void initialize_shape_animation(Shape& shape) const noexcept;
    void initialize_rounded_rectangle_animation(RoundedRectangle& rectangle) const noexcept;
    void initialize_text_animation(Text& text) const noexcept;
};




}