#pragma once

#include <type_traits>
#include <utility>

#include <blackboard/ui/components/component.hpp>
#include <blackboard/ui/context.hpp>
#include <blackboard/ui/focusable.hpp>




namespace bb::ui
{




namespace detail
{
    struct NoAdditionalFocus {};
}


template <ComponentDerived T>
class Popup : public T, public std::conditional_t<std::derived_from<T, Focusable>, detail::NoAdditionalFocus, Focusable>
{
private:
    bool is_shown_ = false;


public:
    Event<> shown;
    Event<> hidden; // Signals the close transition, even if the popup is still animating out.


    template <typename... Args>
    explicit Popup(Args&&... args) : T(std::forward<Args>(args)...)
    {
        this->visible = false;
        this->keybindings.bind("popup.close", { KEY_ESCAPE }, [this] { hide(); }, false, [this] { return is_shown_; });
        this->unfocused.subscribe([this] { close_if_focus_left(); }, "popup.unfocused_callback");
    }


    [[nodiscard]] bool is_shown() const noexcept { return is_shown_; }


    void toggle() noexcept { is_shown_ ? hide() : show(); }
    void toggle(const Vector2& position) noexcept { is_shown_ ? hide() : show(position); }


    void show(const Vector2& position) noexcept
    {
        if (is_shown_)
            return;

        this->set_absolute_position(position);
        show();
    }


    void show() noexcept
    {
        if (is_shown_)
            return;

        this->cancel_exit();
        this->visible = true;
        is_shown_ = true;
        if (this->context)
            this->initialize_if_uninitialized();

        on_show();
        if (!is_shown_)
            return;

        if (this->context && !contains_focus())
            this->context->set_focus_to(this);

        shown.trigger();
    }


    void hide() noexcept
    {
        if (!is_shown_)
            return;

        is_shown_ = false;
        this->begin_exit();
        on_hide();
        if (is_shown_)
            return;

        if (auto* context = this->context; context && contains_focus())
        {
            auto* focused = context->component_with_focus();
            context->set_focus_to(focus_after_hide());
            if (context->component_with_focus() == focused)
                context->set_focus_to(nullptr);
        }

        hidden.trigger();
        this->finish_exit_if_idle(); // Focus and hidden callbacks can also start animations or reopen the popup.
    }


protected:
    virtual void on_show() noexcept {}
    virtual void on_hide() noexcept {} // Set exit targets here; the subtree remains drawable until they settle.
    virtual Component* focus_after_hide() noexcept { return nullptr; }


    void update_self() noexcept override
    {
        close_if_focus_left(); // A descendant may have held focus instead of the popup itself.
        if (is_shown_)
            T::update_self();
    }


private:
    [[nodiscard]] bool contains_focus() const noexcept
    {
        const auto* focused = this->context->component_with_focus();
        return focused && (focused == this || focused->is_child_of(*this));
    }


    void close_if_focus_left() noexcept
    {
        if (is_shown_ && this->context && !contains_focus())
            hide();
    }
};




}
