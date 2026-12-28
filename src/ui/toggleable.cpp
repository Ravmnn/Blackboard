#include <blackboard/ui/toggleable.hpp>




using bb::ui::Toggleable;




void Toggleable::set_toggled(const bool value) noexcept
{
    if (is_toggled_ == value)
        return;

    is_toggled_ = value;
    if (value)
    {
        on_toggled();
        toggled.trigger();
    }
    else
    {
        on_untoggled();
        untoggled.trigger();
    }
}


void Toggleable::toggle() noexcept
{
    set_toggled(!is_toggled_);
}
