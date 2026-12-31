#pragma once

#include <blackboard/ui/components/button.hpp>




namespace bb::editor
{




class ColorMenuButton final : public ui::Button
{
public:
    static constexpr Vector2 DefaultSize = { 60, 60 };


    static constexpr float SpringSpeed = 16;
    static constexpr float SpringDamping = 0.5;

    explicit ColorMenuButton(const Color& color, const ui::ButtonStateStyle& style = { }) noexcept;


    void set_opacity(uint8_t opacity) noexcept;
    [[nodiscard]] static float radial_scale() noexcept { return 1; }
};




}
