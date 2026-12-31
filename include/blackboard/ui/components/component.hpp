#pragma once

#include <memory>
#include <utility>
#include <vector>

#include <blackboard/drawable.hpp>
#include <blackboard/bounds.hpp>
#include <blackboard/activatable.hpp>
#include <blackboard/initializable.hpp>
#include <blackboard/animation/interpolation.hpp>
#include <blackboard/animation/spring.hpp>
#include <blackboard/ui/keybindings.hpp>
#include <blackboard/ui/layout_spec.hpp>




namespace bb::ui
{




class Component;
class Context;
struct ComponentStyle;


template <typename T>
concept ComponentDerived = std::derived_from<T, Component>;


class Component : public Updateable, public Drawable, public Activatable, public Bounds, public Initializable
{
private:
    friend class Context;
    friend class Focusable;
    friend class Layout;
    friend class Scroll;
    friend class ScrollBar;
    friend class RadialLayout;

    Component* parent_ = nullptr;
    std::vector<std::unique_ptr<Component>> children_;
    bool removal_requested_ = false;
    bool required_by_parent_ = false;
    bool exiting_ = false;
    std::vector<animation::Animation*> animations_;

    Vector2 desired_size_ = {};
    std::optional<Rectangle> allocation_; // In the parent's centered coordinate system.

    struct VisualTransform
    {
        float scale = 1;
        Vector2 offset = { };

        [[nodiscard]] Rectangle apply(Rectangle bounds) const noexcept;
    };

    [[nodiscard]] VisualTransform visual_transform(bool include_self) const noexcept;

    void set_context(Context* context) noexcept;
    void initialize_impl() noexcept final;
    void measure(Vector2 available, bool animate) noexcept;
    void allocate(Rectangle slot, Alignment horizontal, Alignment vertical) noexcept;
    void animate_allocation(bool advance_animations) noexcept;
    [[nodiscard]] Vector2 resolve_size(Rectangle slot) const noexcept;
    [[nodiscard]] const LayoutSpec& spec() const noexcept;
    [[nodiscard]] bool participates() const noexcept { return visible && !removal_requested_; }
    [[nodiscard]] bool has_running_animations() const noexcept;


protected:
    ui::Context* context = nullptr;

    // Register member properties once. Geometry updates advance them even during a visual-only exit.
    void register_animation(animation::Animation& property) { animations_.push_back(&property); }
    void begin_exit() noexcept { exiting_ = true; }
    void finish_exit_if_idle() noexcept;
    void cancel_exit() noexcept { exiting_ = false; }


public:
    Keybindings keybindings; // Applies to this component and its focused descendants.

    bool visible = true;
    bool clip = true; // Shape stencil.
    bool clip_children = false; // Shared viewport for child drawing and hit testing.

    animation::ExponentialInterpolation<float> self_opacity{ 1.0f }; // Visual multiplier (0–1) for this component only.
    animation::ExponentialInterpolation<float> opacity{ 1.0f }; // Visual multiplier (0–1) for this component and its descendants.
    animation::ExponentialInterpolation<float> self_scale{ 1.0f }; // Centered on this component, without moving its children.
    animation::ExponentialInterpolation<float> scale{ 1.0f }; // Scales this component and its subtree around the same center.


    // Per-component visibility when the context's debug overlay is enabled.
    bool show_debug_bounds = true;
    bool show_debug_content = true;
    bool show_debug_margins = true;
    bool show_debug_layout = true; // Guides supplied by layout containers.


    std::optional<LayoutSpec> layout; // Opt in outside Layout containers.
    Insets padding;
    animation::Spring<Vector2> relative_position; // Animated offset when layout is set.


    Component() noexcept; // Starts with a LayoutSpec instead of a manual position.
    explicit Component(const Vector2& position) noexcept;

    virtual Component& add_child(std::unique_ptr<Component> child) noexcept;

    template <ComponentDerived T>
    T& add_child(std::unique_ptr<T> child) noexcept
    {
        T& added_child = *child;
        add_child(std::unique_ptr<Component>(std::move(child)));
        return added_child;
    }

    [[nodiscard]] const auto& children() const noexcept { return children_; }


    // These lookups inspect direct children in insertion order.
    template <ComponentDerived T>
    [[nodiscard]] T* get_child() noexcept
    {
        for (const auto& child : children_)
            if (auto* match = dynamic_cast<T*>(child.get()))
                return match;
        return nullptr;
    }

    template <ComponentDerived T>
    [[nodiscard]] const T* get_child() const noexcept
    {
        for (const auto& child : children_)
            if (const auto* match = dynamic_cast<const T*>(child.get()))
                return match;
        return nullptr;
    }

    template <ComponentDerived T>
    [[nodiscard]] std::vector<T*> get_children()
    {
        std::vector<T*> matches;
        for (const auto& child : children_)
            if (auto* match = dynamic_cast<T*>(child.get()))
                matches.push_back(match);
        return matches;
    }

    template <ComponentDerived T>
    [[nodiscard]] std::vector<const T*> get_children() const
    {
        std::vector<const T*> matches;
        for (const auto& child : children_)
            if (const auto* match = dynamic_cast<const T*>(child.get()))
                matches.push_back(match);
        return matches;
    }




    [[nodiscard]] const Component* parent() const noexcept { return parent_; }
    [[nodiscard]] bool accepts_interaction() const noexcept;
    void set_style(const ComponentStyle& style) noexcept;
    [[nodiscard]] float effective_opacity() const noexcept;
    [[nodiscard]] float effective_scale() const noexcept;
    [[nodiscard]] static Color modulate_alpha(Color color, float opacity) noexcept;


    void update() noexcept override;
    void draw() noexcept override;


    [[nodiscard]] Vector2 local_position() const noexcept;
    [[nodiscard]] Vector2 absolute_position() const noexcept { return parent_ ? parent_->absolute_position() + local_position() : local_position(); }
    [[nodiscard]] Vector2 desired_size() const noexcept { return desired_size_; }
    [[nodiscard]] Rectangle bounding_box() const noexcept override;

    [[nodiscard]] Vector2 top_left_relative_position() const noexcept { return local_position() - box_size() / 2; }
    [[nodiscard]] Vector2 top_left_absolute_position() const noexcept { return absolute_position() - box_size() / 2; }

    [[nodiscard]] uint8_t stencil_id() const noexcept;

    void set_absolute_position(const Vector2& position) noexcept;


    [[nodiscard]] Rectangle relative_bounding_box() const noexcept { return bounding_box(); }
    [[nodiscard]] Rectangle absolute_bounding_box() const noexcept;


    template <typename T>
    T* as() noexcept { return dynamic_cast<T*>(this); }


    [[nodiscard]] bool is_child_of(const Component& ancestor) const noexcept;


protected:
    Component& add_required_child(std::unique_ptr<Component> child) noexcept;
    void remove_required_child(Component& child) noexcept;
    [[nodiscard]] virtual bool can_remove_child(const Component&) const noexcept { return true; }
    virtual void initialize() noexcept {} // Called once, before layout and input on the first active update.
    virtual bool on_unhandled_keybinding(KeyChord, bool) { return false; }


    virtual void begin_stencil() noexcept;
    virtual void end_stencil() noexcept;


    virtual bool on_mouse_wheel(Vector2) noexcept { return false; }
    [[nodiscard]] virtual Vector2 child_measure_limit(Vector2 available) const noexcept { return available; }
    virtual void update_geometry() noexcept;
    [[nodiscard]] virtual Vector2 intrinsic_size() const noexcept { return {}; }
    [[nodiscard]] virtual Vector2 measure_content(Vector2 available) const noexcept;
    [[nodiscard]] virtual Insets content_padding() const noexcept { return padding.scaled(1); }
    [[nodiscard]] Rectangle content_box() const noexcept;
    [[nodiscard]] static float aligned_offset(Alignment alignment, float space, bool clamp = true) noexcept;
    virtual void arrange() noexcept;
    virtual void update_self() noexcept;
    virtual void update_inactive() noexcept {} // Advance visuals without processing input.
    [[nodiscard]] virtual std::optional<Rectangle> draw_clip_box() const noexcept { return std::nullopt; }
    virtual void draw_self() noexcept = 0;
    virtual void draw_debug() const noexcept; // Draw in screen coordinates, without component clipping.


    template <typename T, typename F>
        requires ComponentDerived<T> && std::invocable<F&, T*>
    void for_each_children(F&& function)
    {
        for (auto& child : children_)
            if (auto casted = dynamic_cast<T*>(child.get()))
                function(casted);
    }


    template <typename T, typename F>
        requires ComponentDerived<T> && std::invocable<F&, T*>
    void for_each_children_recursive(F&& function)
    {
        for (auto& child : children_)
        {
            if (auto casted = dynamic_cast<T*>(child.get()))
                std::invoke(function, casted);

            child->for_each_children_recursive<T>(function);
        }
    }
};




}
