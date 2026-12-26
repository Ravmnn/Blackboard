#pragma once

#include <blackboard/ui/components/layout.hpp>
#include <blackboard/ui/components/rounded_rectangle.hpp>




namespace bb::ui
{




class Panel : public Layout
{
public:
    RoundedRectangle background; // Drawn in the panel's bounds, outside the layout tree.

    Panel(Direction direction, Vector2 position, Vector2 size, Metrics metrics, const RoundedRectangleStyle& style = {}) noexcept;
    explicit Panel(Direction direction, Metrics metrics = {}, const RoundedRectangleStyle& style = {}) noexcept;


protected:
    void update_geometry() noexcept override;
    void draw_self() noexcept override;
};




}
