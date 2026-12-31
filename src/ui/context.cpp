#include <blackboard/ui/context.hpp>

#include <algorithm>
#include <cmath>

#include <blackboard/debug/profiler.hpp>
#include <blackboard/ui/clickable.hpp>
#include <blackboard/ui/focusable.hpp>




using
bb::debug::Profiler,
bb::ui::Context;




void Context::add_component(std::unique_ptr<Component> component) noexcept
{
    component->set_context(this);
    components_.push_back(std::move(component));
}


void Context::remove_component(Component& component) noexcept
{
    if (component.context == this && !component.required_by_parent_ && (!component.parent_ || component.parent_->can_remove_child(component)))
        component.removal_requested_ = true;
}




bool Context::has_input_focus(const Component& component) const noexcept
{
    return component_with_focus_ == &component && component.accepts_interaction() && IsWindowFocused();
}


bool Context::has_keyboard_focus(const Component& component) const noexcept
{
    return !disable_keyboard_input && has_input_focus(component);
}


void Context::set_focus_to(Component* component) noexcept
{
    if (component == component_with_focus_)
        return;

    auto* next = component ? component->as<Focusable>() : nullptr;
    if (component && (!next || component->context != this || !component->accepts_interaction()))
        return;

    auto* previous = component_with_focus_;
    component_with_focus_ = component;

    if (previous)
        previous->as<Focusable>()->unfocus();

    if (next && component_with_focus_ == component)
        next->focus();
}


void Context::update_focus() noexcept
{
    while (component_with_focus_ && (!component_with_focus_->accepts_interaction()
        || !component_with_focus_->as<Focusable>()->is_focused()))
        set_focus_to(nullptr);
}




void Context::update() noexcept
{
    Profiler::begin("ui::update");

    components_with_mouse_input_.clear();
    update_focus();

    const Rectangle viewport{0, 0, (float)GetScreenWidth(), (float)GetScreenHeight()};
    layout_refresh_requested_ = false;
    layout_components(viewport, true);

    route_keyboard_input();

    const bool window_focused = IsWindowFocused();
    for (size_t i = components_.size(); i > 0; --i)
        route_mouse_input(*components_[i - 1], viewport, window_focused);

    // Bubble from the frontmost hit so interactive children do not swallow their parent's wheel.
    const auto wheel = GetMouseWheelMoveV();
    if (!components_with_mouse_input_.empty() && (wheel.x != 0 || wheel.y != 0))
        for (auto* node = components_with_mouse_input_.front(); node; node = node->parent_)
            if (node->on_mouse_wheel(wheel))
                break;

    for (size_t i = components_.size(); i > 0; --i)
        update_component(*components_[i - 1]);

    update_focus();
    std::erase_if(components_with_mouse_input_, [](const auto* component) { return !component->accepts_interaction(); });
    remove_requested_components(components_);

    if (layout_refresh_requested_)
    {
        layout_refresh_requested_ = false;
        layout_components(viewport, false); // Reflect input-driven changes before drawing, without advancing animations twice.
    }

    Profiler::end();
}


void Context::route_keyboard_input() noexcept
{
    auto* target = component_with_focus_;
    auto* focusable = target ? target->as<Focusable>() : nullptr;
    if (focusable)
        focusable->reset_keyboard_events();

    if (disable_keyboard_input || !IsWindowFocused() || (target && !target->accepts_interaction()))
        return;

    // Poll without draining raylib's character queue or replaying input after a focus transfer.
    for (int id = 1; id <= KEY_KB_MENU; ++id)
    {
        const auto key = (KeyboardKey)id;
        const bool pressed = IsKeyPressed(key);
        const bool repeated = IsKeyPressedRepeat(key);
        const bool down = focusable && IsKeyDown(key);
        const bool released = focusable && IsKeyReleased(key);
        if (!pressed && !repeated && !down && !released)
            continue;

        if (focusable)
        {
            focusable->route_key(key, pressed, repeated, down, released);
            if (!focusable->has_keyboard_focus())
                return;
            if (focusable->key_consumed_)
                continue;
        }

        if (!pressed && !repeated)
            continue;

        dispatch_keybinding(KeyChord::current(key), !pressed);
        if (component_with_focus_ != target || disable_keyboard_input || (focusable && !focusable->has_keyboard_focus()))
            return;
    }
}


void Context::dispatch_keybinding(KeyChord chord, bool repeated) noexcept
{
    const Component* blocked_scope = nullptr;
    for (auto* scope = component_with_focus_; scope; scope = scope->parent_)
    {
        if (scope->keybindings.dispatch(chord, repeated))
            return;
        if (scope->keybindings.block_parent_scopes)
        {
            blocked_scope = scope;
            break;
        }
    }

    if (!blocked_scope && keybindings.dispatch(chord, repeated))
        return;

    // Only unclaimed chords reach fallback handlers, within the same scope boundary.
    for (auto* scope = component_with_focus_; scope; scope = scope->parent_)
        if ((scope->keybindings.enabled && scope->on_unhandled_keybinding(chord, repeated)) || scope == blocked_scope)
            return;
}


void Context::layout_components(Rectangle viewport, bool advance_animations) noexcept
{
    for (size_t index = 0; index < components_.size(); ++index)
    {
        auto* component = components_[index].get(); // Initialization can append roots without moving the components.
        if (!component->participates())
            continue;

        component->measure({ viewport.width, viewport.height }, advance_animations);
        if (!component->participates())
            continue;

        if (component->layout)
            component->allocate(viewport, Alignment::Start, Alignment::Start);
        arrange_component(*component, advance_animations);
    }
}


void Context::arrange_component(Component& component, bool advance_animations) noexcept
{
    if (!component.participates())
        return;

    // The parent has finalized the target; descendants must use the displayed box.
    component.animate_allocation(advance_animations);
    component.arrange();
    for (const auto& child : component.children_)
        arrange_component(*child, advance_animations);
}


void Context::route_mouse_input(Component& component, Rectangle viewport, bool window_focused) noexcept
{
    const auto clipped = child_viewport(component, viewport);
    for (size_t i = component.children_.size(); i > 0; --i)
        route_mouse_input(*component.children_[i - 1], clipped, window_focused);

    auto* clickable = component.as<Clickable>();
    if (!clickable)
        return;

    const bool eligible = component.accepts_interaction() && clickable->can_receive_input();
    const bool blocked = !components_with_mouse_input_.empty() && components_with_mouse_input_.back()->as<Clickable>()->block_input;
    const auto pointer = clickable->mouse_position_provider.screen_mouse_position();

    const bool inside_viewport =
        pointer.x >= viewport.x && pointer.x < viewport.x + viewport.width &&
        pointer.y >= viewport.y && pointer.y < viewport.y + viewport.height;

    const bool pointer_available = window_focused && !disable_mouse_input;
    clickable->caught_mouse_input = eligible && pointer_available && !blocked && inside_viewport && clickable->is_mouse_over();

    if (clickable->caught_mouse_input)
        components_with_mouse_input_.push_back(&component);

    // Existing gestures keep their owner across overlays, including ImGui.
    clickable->route_buttons(eligible && window_focused);
}


void Context::update_component(Component& component, bool exiting) noexcept
{
    exiting = exiting || component.exiting_;
    for (size_t i = component.children_.size(); i > 0; --i)
        update_component(*component.children_[i - 1], exiting);

    if (auto* clickable = component.as<Clickable>(); clickable && (!component.accepts_interaction() || !clickable->can_receive_input()))
    {
        clickable->caught_mouse_input = false;
        clickable->route_buttons(false);
    }

    if (component.exiting_)
        component.finish_exit_if_idle();
    else if (component.accepts_interaction())
        component.update();
    else if (!exiting && component.participates())
        component.update_inactive();

    if (auto* clickable = component.as<Clickable>())
        clickable->finish_pointer_frame();
}


void Context::remove_requested_components(std::vector<std::unique_ptr<Component>>& components) noexcept
{
    std::erase_if(components, [](const auto& component) { return component->removal_requested_; });
    for (const auto& component : components)
        remove_requested_components(component->children_);
}




Rectangle Context::child_viewport(const Component& component, Rectangle viewport) noexcept
{
    if (!component.clip_children)
        return viewport;

    return intersect_viewport(component.absolute_bounding_box(), viewport);
}


Rectangle Context::intersect_viewport(Rectangle bounds, Rectangle viewport) noexcept
{
    const float left = std::ceil(bounds.x);
    const float top = std::ceil(bounds.y);
    const Rectangle pixels{left, top, std::max(0.0f, std::floor(bounds.x + bounds.width) - left),
        std::max(0.0f, std::floor(bounds.y + bounds.height) - top)};
    return GetCollisionRec(viewport, pixels);
}


void Context::draw() noexcept
{
    Profiler::begin("ui::draw");

    const Rectangle viewport{0, 0, static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight())};
    for (const auto& component : components_)
        draw_component(*component, viewport, false);

    // Draw diagnostics only after the normal pass has unwound all clip scopes.
    if (show_debug_wires)
        for (const auto& component : components_)
            draw_component_debug_wires(*component);

    Profiler::end();
}


void Context::draw_component(Component& component, Rectangle viewport, bool scissor_active) noexcept
{
    if (!component.visible || component.removal_requested_)
        return;

    if (const auto bounds = component.draw_clip_box())
    {
        const auto clipped = intersect_viewport(component.visual_transform(true).apply(*bounds), viewport);
        if (clipped.width > 0 && clipped.height > 0)
        {
            BeginScissorMode((int)clipped.x, (int)clipped.y, (int)clipped.width, (int)clipped.height);
            component.draw();
            if (scissor_active)
                BeginScissorMode((int)viewport.x, (int)viewport.y, (int)viewport.width, (int)viewport.height);
            else
                EndScissorMode();
        }
    }
    else
        component.draw();

    if (component.children_.empty())
        return;

    const auto clipped = component.clip_children
        ? intersect_viewport(component.visual_transform(false).apply(component.absolute_bounding_box()), viewport)
        : viewport;
    if (clipped.width <= 0 || clipped.height <= 0)
        return;

    if (component.clip_children)
        BeginScissorMode((int)clipped.x, (int)clipped.y, (int)clipped.width, (int)clipped.height);

    for (const auto& child : component.children_)
        draw_component(*child, clipped, scissor_active || component.clip_children);

    if (component.clip_children)
    {
        if (scissor_active)
            BeginScissorMode((int)viewport.x, (int)viewport.y, (int)viewport.width, (int)viewport.height);
        else
            EndScissorMode();
    }
}


void Context::draw_component_debug_wires(const Component& component) noexcept
{
    if (!component.participates())
        return;

    component.draw_debug();
    for (const auto& child : component.children_)
        draw_component_debug_wires(*child);
}
