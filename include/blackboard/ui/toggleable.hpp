#pragma once

#include <blackboard/event.hpp>




namespace bb::ui
{




class Toggleable
{
private:
    bool is_toggled_ = false;


public:
    Event<> toggled;
    Event<> untoggled;


    virtual ~Toggleable() = default;


    [[nodiscard]] bool is_toggled() const noexcept { return is_toggled_; }
    void set_toggled(bool value) noexcept;
    void toggle() noexcept;


protected:
    virtual void on_toggled() noexcept {}
    virtual void on_untoggled() noexcept {}
};




}
