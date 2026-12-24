#pragma once

#include <memory>
#include <vector>

#include <blackboard/drawable.hpp>
#include <blackboard/bounds.hpp>
#include <blackboard/activatable.hpp>
#include <blackboard/animation/interpolation.hpp>
#include <blackboard/animation/spring.hpp>
#include <blackboard/ui/layout_spec.hpp>




namespace bb::ui
{




class Component;
class Context;


template <typename T>
concept ComponentDerived = std::derived_from<T, Component>;


class Component : public Updateable, public Drawable, public Activatable, public Bounds
{
public:
    static constexpr float DefaultSpringSpeed = 12.0f;
    static constexpr float DefaultSpringDamping = 0.6f;
    static constexpr float DefaultInterpolationSpeed = 5;


private:
    friend class Context;
    friend class Layout;

    Component* parent_ = nullptr;
    std::vector<std::unique_ptr<Component>> children_;
    bool removal_requested_ = false;

    Vector2 desired_size_ = {};
    std::optional<Rectangle> allocation_; // In the parent's centered coordinate system.

    void set_context(Context* context) noexcept;
    void measure(Vector2 available, bool animate) noexcept;
    void allocate(Rectangle slot, Alignment horizontal, Alignment vertical) noexcept;
    [[nodiscard]] Vector2 resolve_size(Rectangle slot) const noexcept;
    [[nodiscard]] static float aligned_offset(Alignment alignment, float space) noexcept;
    [[nodiscard]] const LayoutSpec& spec() const noexcept;
    [[nodiscard]] bool participates() const noexcept { return visible && !removal_requested_; }


protected:
    ui::Context* ui_context = nullptr;


public:
    bool visible = true;
    bool clip = true; // Shape stencil.
    bool clip_children = false; // Shared viewport for child drawing and hit testing.


    std::optional<LayoutSpec> layout; // Opt in outside Layout containers.
    Insets padding;
    animation::Spring<Vector2> relative_position; // Animated offset when layout is set.


    explicit Component(const Vector2& relative_position) noexcept;

    Component& add_child(std::unique_ptr<Component> child) noexcept;
    [[nodiscard]] const auto& children() const noexcept { return children_; }
    [[nodiscard]] const Component* parent() const noexcept { return parent_; }
    [[nodiscard]] bool accepts_interaction() const noexcept;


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
    virtual void begin_stencil() noexcept;
    virtual void end_stencil() noexcept;


    virtual void update_geometry() noexcept;
    [[nodiscard]] virtual Vector2 intrinsic_size() const noexcept { return {}; }
    [[nodiscard]] virtual Vector2 measure_content(Vector2 available) const noexcept;
    [[nodiscard]] virtual Insets content_padding() const noexcept { return padding.scaled(1); }
    [[nodiscard]] Rectangle content_box() const noexcept;
    virtual void arrange() noexcept;
    virtual void update_self() noexcept;
    virtual void update_inactive() noexcept {} // Advance visuals without processing input.
    [[nodiscard]] virtual std::optional<Rectangle> draw_clip_box() const noexcept { return std::nullopt; }
    virtual void draw_self() noexcept = 0;


    template <typename T> requires ComponentDerived<T>
    void for_each_children(const std::function<void (T*)>& function)
    {
        for (auto& child : children_)
            if (auto casted = dynamic_cast<T*>(child.get()))
                function(casted);
    }


    template <typename T>
    static animation::Spring<T> create_default_spring(const T& current) noexcept
    {
        return animation::Spring<T>(current, DefaultSpringDamping, DefaultSpringSpeed);
    }


    template <typename T>
    static animation::ExponentialInterpolation<T> create_default_exponential_interpolation(const T& current) noexcept
    {
        return animation::ExponentialInterpolation<T>(current, DefaultInterpolationSpeed);
    }
};




}
