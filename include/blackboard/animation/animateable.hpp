#pragma once

#include <blackboard/updateable.hpp>




namespace bb::animation
{




class Animation : public Updateable
{
public:
    [[nodiscard]] virtual bool is_animating() const noexcept = 0;
};


template <typename T>
class Animateable : public Animation
{
public:
    T current = {}, target = {};
    bool immediate = false;


    Animateable() = default;
    explicit Animateable(const T& current) noexcept
        : current(current), target(current) {}


    operator T() const noexcept { return current; }
    T& operator=(const T& value) noexcept
    {
        if (immediate)
            return current = target = value;

        return target = value;
    }


    void finish() noexcept { current = target; }


    virtual void set_value_immediately(const T& value) noexcept { current = target = value; }

    T& set_target_and_update(const T& target) noexcept
    {
        this->target = target;
        update();

        return current;
    }
};





}