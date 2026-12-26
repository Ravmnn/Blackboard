#pragma once

#include <blackboard/ui/components/button.hpp>
#include <blackboard/ui/components/radial_layout.hpp>




namespace bb::editor
{




// TODO: after supporting color add/remove operations, make the menu use a multi circle row approach for when there are many colors
class ColorMenu : public ui::RadialLayout, public ui::Focusable
{
private:
    static constexpr float OpacityInterpolationSpeed = 10;


    bool is_shown_ = false;
    Component& focus_to_restore_;
    animation::ExponentialInterpolation<float> opacity_;


public:
    static constexpr float HiddenRadius = 50;
    static constexpr float ShownRadius = 170;
    static constexpr unsigned int HiddenOpacity = 0;
    static constexpr unsigned int ShownOpacity = 255;


    Event<Color> color_selected;


    explicit ColorMenu(Component& focus_to_restore) noexcept;


    void toggle(const Vector2& position) noexcept;
    void show(const Vector2& position) noexcept;
    void hide() noexcept;


    void add_colors(const std::initializer_list<Color>& colors) noexcept;
    void add_color(const Color& color) noexcept;


protected:
    void initialize() noexcept override;

    void update_geometry() noexcept override;
    void update_self() noexcept override;


    Vector2 get_position_for_child(Component& child, size_t index, size_t count) noexcept override;


    void on_color_selected(const Color& color) noexcept;


    void set_children_ignore_input(const bool ignore) noexcept {
        for_each_children<ui::Button>([ignore](ui::Button* const child) { child->ignore_input = ignore; });
    }

    void on_unfocus() noexcept override;
};




}
