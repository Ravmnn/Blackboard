#pragma once

#include <cmath>

#include <algorithm>
#include <optional>

#include <raylib.h>
#include <raymath.h>

#include <blackboard/animation/animateable.hpp>




namespace bb::animation
{




template <typename T>
class Spring : public Animateable<T>
{
public:
    using Animateable<T>::operator=;


    std::optional<T> max, min;

    T velocity = {};

    float damping;
    float speed;


    Spring(const T& current, const float damping, const float speed) noexcept : Animateable<T>(current),
        damping(damping), speed(speed) {}

    Spring(const T& current) noexcept : Spring(current, 0, 0)
    {
        this->immediate = false;
    }


    [[nodiscard]] bool is_animating() const noexcept override
    {
        if (this->immediate || speed <= 0)
            return false;

        const auto destination = constrained(this->target);
        if (this->current != destination)
            return true;

        // An underdamped spring can cross its target before coming to rest.
        return destination == this->target && magnitude(velocity) > 0.01f;
    }


    void update() noexcept override
    {
        const float dt = GetFrameTime();

        const float omega = speed;
        const float zeta = damping;

        const float omega_squared = omega * omega;
        const float dt_omega_squared = dt * omega_squared;
        const float dt2_omega_squared = dt * dt_omega_squared;
        const float f = 1.0f + 2.0f * dt * omega * zeta;
        const float inverse_determinant = 1.0f / (f + dt2_omega_squared);

        const T new_value = (this->current * f + velocity * dt + this->target * dt2_omega_squared) * inverse_determinant;
        const T new_velocity = (velocity + (this->target - this->current) * dt_omega_squared) * inverse_determinant;

        this->current = new_value;
        velocity = new_velocity;

        clamp_current();
    }


    void set_value_immediately(const T& value) noexcept override { Animateable<T>::set_value_immediately(value); velocity = {}; }


protected:
    void clamp_current() noexcept
    {
        this->current = constrained(this->current);

        constexpr float Epsilon = 0.01f;

        if (this->immediate || magnitude(this->target - this->current) <= Epsilon)
            this->current = this->target;
    }


    [[nodiscard]] T constrained(T value) const noexcept
    {
        if (min) value = std::max(value, *min);
        if (max) value = std::min(value, *max);
        return value;
    }


    [[nodiscard]] static float magnitude(T value) noexcept { return std::abs(value); }
};


template<> inline Vector2 Spring<Vector2>::constrained(Vector2 value) const noexcept
{
    if (min) value = Vector2Max(value, *min);
    if (max) value = Vector2Min(value, *max);
    return value;
}


template<> inline float Spring<Vector2>::magnitude(Vector2 value) noexcept { return Vector2Length(value); }




}