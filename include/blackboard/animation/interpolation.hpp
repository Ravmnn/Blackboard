#pragma once

#include <blackboard/animation/interpolate.hpp>
#include <blackboard/animation/animateable.hpp>




namespace bb::animation
{




template <typename T>
class ExponentialInterpolation : public Animateable<T>
{
public:
    using Animateable<T>::operator=;


    float speed = 0, smoothing = 0.005f;


    ExponentialInterpolation() = default;
    ExponentialInterpolation(const T& current, const float speed, const float smoothing = 0.005f) noexcept : Animateable<T>(current),
        speed(speed), smoothing(smoothing) {}

    ExponentialInterpolation(const T& current) noexcept : ExponentialInterpolation(current, 0)
    {
        this->immediate = false;
    }


    [[nodiscard]] bool is_animating() const noexcept override
    {
        return !this->immediate && speed > 0 && smoothing < 1 && !Interpolate::equal(this->current, this->target);
    }


    void update() noexcept override
    {
        const auto next = Interpolate::exponential(this->current, this->target, smoothing, speed);
        // Rounding can leave a color one channel step away from its target forever.
        if (is_animating() && GetFrameTime() > 0 && Interpolate::equal(this->current, next))
            this->current = this->target;
        else
            this->current = next;
    }
};




template <typename T>
class LinearInterpolation : public Animateable<T>
{
public:
    using Animateable<T>::operator=;


    float t = 0;


    LinearInterpolation() = default;
    LinearInterpolation(const T& current, const float t) noexcept : Animateable<T>(current),
        t(t) {}


    [[nodiscard]] bool is_animating() const noexcept override
    {
        return !this->immediate && t > 0 && !Interpolate::equal(this->current, this->target);
    }


    void update() noexcept override
    {
        const auto next = Interpolate::linear(this->current, this->target, t);
        this->current = is_animating() && Interpolate::equal(this->current, next) ? this->target : next;
    }
};




}