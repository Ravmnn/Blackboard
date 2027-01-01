#pragma once

#include <array>

#include <blackboard/animation/interpolation.hpp>
#include <blackboard/animation/spring.hpp>
#include <blackboard/app/editor/stroke/trail.hpp>
#include <blackboard/bounds.hpp>
#include <blackboard/drawable.hpp>
#include <blackboard/rendering/effects/bubble.hpp>




namespace bb::editor
{




struct BubblePhysics
{
    float stiffness = 260; // Restoring acceleration per unit deformation (s^-2).
    float damping = 13; // Radial velocity decay rate (s^-1).
    float surface_tension = 340; // Coupling between neighboring springs (s^-2).
    float inertia = 9; // Radial impulse per unit change in normalized pointer velocity (s^-1).
    float reference_speed = 1100; // Screen pixels per second for full motion drive.
    float max_deformation = 0.1f; // Spring travel in rest radii; zero keeps the bubble round.
};


class Bubble : public Updateable, public Drawable, public Bounds
{
private:
    static constexpr int NodeCount = 24;

    struct Node
    {
        Vector2 direction;
        float displacement = 0; // Measured in rest radii so resizing does not add an impulse.
        float speed = 0;
    };


    std::array<Node, NodeCount> nodes_;
    Vector2 last_position_ = { };
    Vector2 position_ = { };
    Vector2 screen_position_ = { };
    Vector2 flow_ = { };
    bool initialized_ = false;

    rendering::BubbleEffect effect_{ NodeCount, Trail::MaxSamples };
    std::array<float, NodeCount> radii_;
    float extent_ = 0;
    float minimum_radius_ = 0;


public:
    const Camera2D& camera;

    Vector2 target = { };
    BubblePhysics physics;

    animation::Spring<float> half_thickness;
    animation::ExponentialInterpolation<float> outline_thickness;
    animation::ExponentialInterpolation<Color> color;
    animation::ExponentialInterpolation<Color> outline_color;

    Trail trail;


    Bubble(const Camera2D& camera, float thickness) noexcept;


    void update() noexcept override;
    void draw() noexcept override;


    [[nodiscard]] Vector2 position() const noexcept { return position_; }
    [[nodiscard]] Vector2 velocity() const noexcept { return position_ - last_position_; }

    [[nodiscard]] Rectangle bounding_box() const noexcept override;


protected:
    void reset_motion(Vector2 position) noexcept;


    virtual void update_trail() noexcept;
    virtual void update_thickness() noexcept;
    virtual void update_color() noexcept;


private:
    void update_motion(Vector2 screen_delta, float dt) noexcept;
    void update_contour() noexcept;
};




}
