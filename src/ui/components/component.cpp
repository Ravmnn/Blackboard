#include <blackboard/ui/components/component.hpp>

#include <cmath>

#include <algorithm>

#include <blackboard/ui/context.hpp>
#include <blackboard/rendering/rlgl.hpp>
#include <blackboard/rendering/stencil.hpp>
#include <blackboard/ui/components/component_stencil.hpp>




using
bb::rendering::Stencil,
bb::ui::Component,
bb::ui::LayoutSpec;




Component::Component() noexcept :
    Component(Vector2{ })
{
    layout.emplace();
}


Component::Component(const Vector2& relative_position) noexcept :
    relative_position(relative_position)
{
    this->relative_position.immediate = true;
    register_animation(this->relative_position);
    register_animation(self_opacity);
    register_animation(opacity);
    register_animation(self_scale);
    register_animation(scale);

    enable();
}


Component& Component::add_child(std::unique_ptr<Component> child) noexcept
{
    child->parent_ = this;
    child->set_context(context);
    children_.push_back(std::move(child));
    return *children_.back();
}


Component& Component::add_required_child(std::unique_ptr<Component> child) noexcept
{
    child->required_by_parent_ = true;
    return Component::add_child(std::move(child));
}


void Component::remove_required_child(Component& child) noexcept
{
    if (context)
    {
        // The context may still hold focus or input references to this subtree.
        child.removal_requested_ = true;
        context->request_layout_refresh();
        return;
    }

    std::erase_if(children_, [&child](const auto& candidate) { return candidate.get() == &child; });
}


void Component::set_context(Context* context) noexcept
{
    this->context = context;
    for (const auto& child : children_)
        child->set_context(context);
}


bool Component::accepts_interaction() const noexcept
{
    for (const auto* node = this; node; node = node->parent_)
        if (!node->participates() || !node->active() || node->exiting_)
            return false;

    return true;
}




void Component::update() noexcept
{
    if (!active() || removal_requested_)
        return;

    initialize_if_uninitialized();

    if (!active() || removal_requested_)
        return;

    if (!context)
        update_geometry();

    if (exiting_)
    {
        finish_exit_if_idle();
        return;
    }

    update_self();
}




void Component::initialize_impl() noexcept
{
    if (initialized())
        return;

    Initializable::initialize_impl(); // Mark first so a reentrant update cannot initialize again.
    initialize();
}




void Component::draw() noexcept
{
    if (!visible)
        return;

    const auto transform = visual_transform(false);
    if (transform.scale <= 0)
        return;

    const rendering::ScopedVisualScale subtree(transform.scale, transform.offset);
    begin_stencil(); // Descendant masks must not inherit self_scale.
    if (self_scale.current > 0)
    {
        const auto offset = self_scale.current == 1 ? Vector2{ } : absolute_position() * (1 - self_scale.current);
        const rendering::ScopedVisualScale local(self_scale.current, offset);
        draw_self();
    }
    end_stencil();
}


void Component::set_style(const ComponentStyle& style) noexcept
{
    const bool animate = accepts_interaction();
    const auto apply = [animate](auto& property, float value)
    {
        if (animate && property.speed > 0)
            property = value;
        else
            property.set_value_immediately(value);
    };

    apply(self_opacity, style.self_opacity);
    apply(opacity, style.opacity);
    apply(self_scale, style.self_scale);
    apply(scale, style.scale);
}


Rectangle Component::VisualTransform::apply(Rectangle bounds) const noexcept
{
    return { bounds.x * scale + offset.x, bounds.y * scale + offset.y, bounds.width * scale, bounds.height * scale };
}


Component::VisualTransform Component::visual_transform(bool include_self) const noexcept
{
    VisualTransform transform;
    for (auto* node = this; node; node = node->parent_)
    {
        float factor = std::max(0.0f, node->scale.current);
        if (node == this && include_self)
            factor *= std::max(0.0f, self_scale.current);
        if (factor == 1)
            continue;

        // Compose from the innermost pivot outwards, including each child's displacement.
        transform.offset = transform.offset * factor + node->absolute_position() * (1 - factor);
        transform.scale *= factor;
    }
    return transform;
}


float Component::effective_scale() const noexcept
{
    return visual_transform(true).scale;
}


float Component::effective_opacity() const noexcept
{
    float result = std::clamp(self_opacity.current, 0.0f, 1.0f);
    for (const auto* node = this; node; node = node->parent_)
        result *= std::clamp(node->opacity.current, 0.0f, 1.0f);

    return result;
}


Color Component::modulate_alpha(Color color, float opacity) noexcept
{
    color.a = (unsigned char)std::round(color.a * std::clamp(opacity, 0.0f, 1.0f));
    return color;
}


void Component::draw_debug() const noexcept
{
    const bool draw_bounds = show_debug_bounds && (!context || context->show_debug_bounds);
    const bool draw_content = show_debug_content && (!context || context->show_debug_content);
    const bool draw_margins = show_debug_margins && (!context || context->show_debug_margins);
    if (!draw_bounds && !draw_content && !draw_margins)
        return;

    const auto bounds = absolute_bounding_box();
    if (draw_margins && allocation_)
    {
        const auto margin = spec().margin.scaled(1);
        const auto extent = margin.extent();
        if (extent.x > 0 || extent.y > 0)
        {
            const Rectangle outer{ bounds.x - margin.left, bounds.y - margin.top, bounds.width + extent.x, bounds.height + extent.y };
            if (outer.width > 0 && outer.height > 0)
                DrawRectangleLinesEx(outer, 1, MAGENTA);
        }
    }

    if (draw_content)
    {
        auto content = content_box();
        if (content.width > 0 && content.height > 0
            && (!show_debug_bounds || content.width != bounds.width || content.height != bounds.height))
        {
            const auto center = absolute_position();
            content.x += center.x;
            content.y += center.y;
            DrawRectangleLinesEx(content, 1, GOLD);
        }
    }

    if (draw_bounds && layout && allocation_ && allocation_->width > 0 && allocation_->height > 0)
    {
        auto box = *allocation_;
        if (parent_)
        {
            const auto origin = parent_->absolute_position();
            box.x += origin.x;
            box.y += origin.y;
        }
        DrawRectangleLinesEx(box, 1, RED);
    }

    if (draw_bounds && bounds.width > 0 && bounds.height > 0)
        DrawRectangleLinesEx(bounds, 1, SKYBLUE);
}




void Component::begin_stencil() noexcept
{
    if (!clip)
        return;

    Stencil::enable();
    Stencil::begin_write(GL_EQUAL, stencil_id(), GL_INCR);
}


void Component::end_stencil() noexcept
{
    if (clip)
        Stencil::disable();
}




void Component::update_geometry() noexcept
{
    for (auto* property : animations_)
        property->update();
}


bool Component::has_running_animations() const noexcept
{
    if (!active() || !participates())
        return false;

    for (const auto* property : animations_)
        if (property->is_animating())
            return true;

    for (const auto& child : children_)
        if (child->has_running_animations())
            return true;

    return false;
}


void Component::finish_exit_if_idle() noexcept
{
    if (exiting_ && !has_running_animations())
    {
        visible = false;
        exiting_ = false;
    }
}


void Component::update_self() noexcept
{}




uint8_t Component::stencil_id() const noexcept
{
    return ComponentStencil::get_stencil_id_of_component(*this);
}




Vector2 Component::local_position() const noexcept
{
    if (!allocation_)
        return relative_position;

    const auto& box = *allocation_;
    return Vector2{box.x + box.width / 2, box.y + box.height / 2} + relative_position.current;
}


void Component::set_absolute_position(const Vector2& position) noexcept
{
    relative_position = relative_position.current + (position - absolute_position());
}


Rectangle Component::bounding_box() const noexcept
{
    if (allocation_)
    {
        auto box = *allocation_;
        box.x += relative_position.current.x;
        box.y += relative_position.current.y;
        return box;
    }

    const auto size = intrinsic_size();
    const auto origin = relative_position.current - size / 2;
    return {origin.x, origin.y, size.x, size.y};
}


Rectangle Component::absolute_bounding_box() const noexcept
{
    const Vector2 absolute_position = top_left_absolute_position();
    const Vector2 size = box_size();

    return { absolute_position.x, absolute_position.y, size.x, size.y };
}


Rectangle Component::content_box() const noexcept
{
    const auto size = box_size();
    return content_padding().inset({-size.x / 2, -size.y / 2, size.x, size.y});
}




const LayoutSpec& Component::spec() const noexcept
{
    static const LayoutSpec Default{};
    return layout ? *layout : Default;
}


void Component::measure(Vector2 available, bool animate) noexcept
{
    if (!participates())
        return;

    if (animate && active())
    {
        initialize_if_uninitialized();
        if (!participates())
            return;
    }

    allocation_.reset(); // Never measure the result of the previous allocation.
    if (animate && active())
        update_geometry();

    const auto& rules = spec();
    const auto insets = content_padding().extent();
    auto limit = box_size();
    if (layout)
    {
        available = Vector2Max({}, available - rules.margin.scaled(1).extent());
        limit = {rules.width.preferred(available.x), rules.height.preferred(available.y)};
    }

    const auto inner = Vector2Max({}, limit - insets);
    const auto child_limit = child_measure_limit(inner);
    for (size_t index = 0; index < children_.size(); ++index)
        children_[index]->measure(child_limit, animate && active()); // Initialization can append children during measurement.

    if (!layout)
    {
        desired_size_ = Vector2Max({}, limit);
        return;
    }

    const auto content = Vector2Min(measure_content(inner) + insets, limit);
    desired_size_ = {rules.width.preferred(content.x), rules.height.preferred(content.y)};
}


Vector2 Component::measure_content(Vector2 /*available*/) const noexcept
{
    auto size = box_size();
    for (const auto& child : children_)
        if (child->participates() && child->layout)
            size = Vector2Max(size, child->desired_size_ + child->layout->margin.scaled(1).extent());

    return size;
}


Vector2 Component::resolve_size(Rectangle slot) const noexcept
{
    return {
        spec().width.resolve(desired_size_.x, slot.width),
        spec().height.resolve(desired_size_.y, slot.height)
    };
}


float Component::aligned_offset(Alignment alignment, float space, bool clamp) noexcept
{
    if (alignment == Alignment::Start || (clamp && space <= 0))
        return 0;

    return alignment == Alignment::Center ? space / 2 : space;
}


void Component::allocate(Rectangle slot, Alignment horizontal, Alignment vertical) noexcept
{
    const auto& rules = spec();
    slot = rules.margin.scaled(1).inset(slot);
    const auto size = resolve_size(slot);
    allocation_ = {
        slot.x + aligned_offset(rules.horizontal.value_or(horizontal), slot.width - size.x, rules.clamp_alignment),
        slot.y + aligned_offset(rules.vertical.value_or(vertical), slot.height - size.y, rules.clamp_alignment),
        size.x, size.y
    };
}


void Component::animate_allocation(bool advance_animations) noexcept
{
    if (!layout)
        return;

    auto& springs = layout->animation;
    if (!allocation_)
    {
        springs.initialized_ = false;
        return;
    }

    // Advance only after layout has set the targets, not during the geometry measurement pass.
    const auto apply = [&springs, advance_animations](animation::Spring<Vector2>& spring, Vector2 target, bool animate)
    {
        if (springs.initialized_ && animate && !spring.immediate && spring.speed > 0)
        {
            spring.target = target;
            if (advance_animations)
                spring.update();
        }
        else
            spring.set_value_immediately(target);

        return spring.current;
    };

    auto& box = *allocation_;
    const auto position = apply(springs.position, { box.x, box.y }, layout->animate_position);
    const auto size = Vector2Max({}, apply(springs.size, { box.width, box.height }, layout->animate_size));
    box = { position.x, position.y, size.x, size.y };
    springs.initialized_ = true;
}


void Component::arrange() noexcept
{
    const auto slot = content_box();
    for (const auto& child : children_)
        if (child->participates() && child->layout)
            child->allocate(slot, Alignment::Start, Alignment::Start);
}




bool Component::is_child_of(const Component& ancestor) const noexcept
{
    for (auto* node = parent_; node; node = node->parent_)
        if (node == &ancestor)
            return true;

    return false;
}
