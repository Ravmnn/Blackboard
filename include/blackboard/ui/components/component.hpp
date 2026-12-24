#pragma once

#include <memory>
#include <vector>

#include <blackboard/drawable.hpp>
#include <blackboard/bounds.hpp>
#include <blackboard/activatable.hpp>
#include <blackboard/animation/interpolation.hpp>
#include <blackboard/animation/spring.hpp>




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

    Component* parent_ = nullptr;
    std::vector<std::unique_ptr<Component>> children_;
    bool removal_requested_ = false;

    void set_context(Context* context) noexcept;


protected:
    ui::Context* ui_context = nullptr;


public:
    bool visible = true;
    bool clip = true; // Shape stencil.
    bool clip_children = false; // Shared viewport for child drawing and hit testing.


    animation::Spring<Vector2> relative_position;


    explicit Component(const Vector2& relative_position) noexcept;

    Component& add_child(std::unique_ptr<Component> child) noexcept;
    [[nodiscard]] const auto& children() const noexcept { return children_; }
    [[nodiscard]] const Component* parent() const noexcept { return parent_; }
    [[nodiscard]] bool accepts_interaction() const noexcept;


    void update() noexcept override;
    void draw() noexcept override;


    [[nodiscard]] Vector2 absolute_position() const noexcept { return parent_ ? parent_->absolute_position() + relative_position : (Vector2)relative_position; }

    [[nodiscard]] Vector2 top_left_relative_position() const noexcept { return relative_position - box_size() / 2; }
    [[nodiscard]] Vector2 top_left_absolute_position() const noexcept { return absolute_position() - box_size() / 2; }

    [[nodiscard]] uint8_t stencil_id() const noexcept;

    void set_absolute_position(const Vector2& position) noexcept { relative_position = position - (parent_ ? parent_->absolute_position() : Vector2{}); }


    [[nodiscard]] Rectangle relative_bounding_box() const noexcept { return bounding_box(); }
    [[nodiscard]] Rectangle absolute_bounding_box() const noexcept;


    template <typename T>
    T* as() noexcept { return dynamic_cast<T*>(this); }


    [[nodiscard]] bool is_child_of(const Component& ancestor) const noexcept;


protected:
    virtual void begin_stencil() noexcept;
    virtual void end_stencil() noexcept;


    virtual void arrange() noexcept {}
    virtual void update_self() noexcept;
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