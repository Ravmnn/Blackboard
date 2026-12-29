#pragma once

#include <blackboard/ui/style.hpp>
#include <blackboard/ui/context_component_factory.hpp>
#include <blackboard/ui/components/component.hpp>




namespace bb::ui
{




class Context : public Updateable, public Drawable
{
private:
    std::vector<std::unique_ptr<Component>> components_;
    std::vector<Component*> components_with_mouse_input_;
    Component* component_with_focus_ = nullptr;
    bool layout_refresh_requested_ = false;


public:
    Style style; // Used when constructing components with this context.
    ContextComponentFactory factory;
    Keybindings keybindings; // Global fallback, also available without a focused component.


    Context() : factory(*this) {}


    bool disable_mouse_input = false;
    bool disable_keyboard_input = false;


    bool show_debug_wires = false;
    bool show_debug_bounds = true;
    bool show_debug_content = true;
    bool show_debug_margins = true;
    bool show_debug_layout = true;


    void update() noexcept override;
    void draw() noexcept override;
    void request_layout_refresh() noexcept { layout_refresh_requested_ = true; }


    void add_component(std::unique_ptr<Component> component) noexcept;
    void remove_component(Component& component) noexcept; // Destruction is deferred until update.

    [[nodiscard]] const auto& components() const noexcept { return components_; }
    [[nodiscard]] const auto& components_with_mouse_input() const noexcept { return components_with_mouse_input_; }
    [[nodiscard]] Component* component_with_focus() noexcept { return component_with_focus_; }
    [[nodiscard]] bool has_input_focus(const Component& component) const noexcept;
    [[nodiscard]] bool has_keyboard_focus(const Component& component) const noexcept;

    void set_focus_to(Component* component) noexcept;


private:
    void update_focus() noexcept;
    void route_keyboard_input() noexcept;
    void dispatch_keybinding(KeyChord chord, bool repeated) noexcept;
    void layout_components(Rectangle viewport, bool advance_animations) noexcept;
    void arrange_component(Component& component, bool advance_animations) noexcept;
    void route_mouse_input(Component& component, Rectangle viewport, bool window_focused) noexcept;
    void update_component(Component& component, bool exiting = false) noexcept;
    void draw_component(Component& component, Rectangle viewport, bool scissor_active) noexcept;
    static void draw_component_debug_wires(const Component& component) noexcept;
    void remove_requested_components(std::vector<std::unique_ptr<Component>>& components) noexcept;

    [[nodiscard]] static Rectangle child_viewport(const Component& component, Rectangle viewport) noexcept;
    [[nodiscard]] static Rectangle intersect_viewport(Rectangle bounds, Rectangle viewport) noexcept;
};




}
