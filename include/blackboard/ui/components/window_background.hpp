#pragma once

#include <blackboard/ui/components/component.hpp>




namespace bb::ui
{




// Add before other roots in the context to draw behind them.
class WindowBackground final : public Component
{
public:
    Color color;


    explicit WindowBackground(Color color) noexcept;


    [[nodiscard]] Rectangle bounding_box() const noexcept override;
    void draw() noexcept override;


protected:
    void arrange() noexcept override;
    void draw_self() noexcept override;
};




}
