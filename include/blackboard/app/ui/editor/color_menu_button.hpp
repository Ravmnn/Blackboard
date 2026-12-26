#pragma once

#include <blackboard/ui/components/button.hpp>




namespace bb::editor
{




class ColorMenuButton final : public ui::Button
{
public:
    static constexpr Vector2 DefaultSize = { 60, 60 };
    static constexpr Vector2 DefaultHoveredSize = { 70, 70 };
    static constexpr float DefaultRadius = DefaultSize.x / 2;
    static constexpr float DefaultOutlineThickness = 2;
    static constexpr Color DefaultOutlineColor = { 50, 50, 50, 255 };

    static constexpr float SpringSpeed = 16;
    static constexpr float SpringDamping = 0.5;

    explicit ColorMenuButton(const Color& color) noexcept;


    void set_opacity(uint8_t opacity) noexcept;
    [[nodiscard]] float radial_scale() const noexcept;


protected:
    void on_entered() noexcept override;
    void on_leaved() noexcept override;
};




}
