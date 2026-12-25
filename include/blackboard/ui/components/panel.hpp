#pragma once

#include <blackboard/rendering/effects/rounded_rectangle.hpp>
#include <blackboard/ui/style.hpp>
#include <blackboard/ui/components/layout.hpp>




namespace bb::ui
{




// TODO: Panel should use RoundedRectangle
class Panel : public Layout
{
private:
    rendering::RoundedRectangleEffect effect_;


public:
    float radius = 0;
    Color color = WHITE;
    float outline_thickness = 0;
    Color outline_color = WHITE;


    using Layout::Layout;

    Panel(Direction direction, Vector2 position, Vector2 size, Metrics metrics, const RoundedRectangleStyle& style = {}) noexcept;
    explicit Panel(Direction direction, Metrics metrics = {}, const RoundedRectangleStyle& style = {}) noexcept;


private:
    void apply_style(const RoundedRectangleStyle& style) noexcept;
    void draw_self() noexcept override;
};




}
