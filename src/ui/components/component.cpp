#include <blackboard/ui/components/component.hpp>

#include <blackboard/ui/components/component_stencil.hpp>




using
bb::rendering::Stencil,
bb::ui::Component;




Component::Component(const Vector2& relative_position) noexcept :
    relative_position(relative_position, DefaultSpringDamping, DefaultSpringSpeed)
{
    enable();
}


Component& Component::add_child(std::unique_ptr<Component> child) noexcept
{
    child->parent_ = this;
    child->set_context(ui_context);
    children_.push_back(std::move(child));
    return *children_.back();
}


void Component::set_context(Context* context) noexcept
{
    ui_context = context;
    for (const auto& child : children_)
        child->set_context(context);
}


bool Component::accepts_interaction() const noexcept
{
    for (const auto* node = this; node; node = node->parent_)
        if (!node->visible || !node->active() || node->removal_requested_)
            return false;

    return true;
}




void Component::update() noexcept
{
    if (!active())
        return;

    update_self();
}




void Component::draw() noexcept
{
    if (!visible)
        return;

    begin_stencil();
    draw_self();
    end_stencil();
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




void Component::update_self() noexcept
{
    relative_position.update();
}




uint8_t Component::stencil_id() const noexcept
{
    return ComponentStencil::get_stencil_id_of_component(*this);
}




Rectangle Component::absolute_bounding_box() const noexcept
{
    const Vector2 absolute_position = top_left_absolute_position();
    const Vector2 size = box_size();

    return { absolute_position.x, absolute_position.y, size.x, size.y };
}




bool Component::is_child_of(const Component& ancestor) const noexcept
{
    for (auto* node = parent_; node; node = node->parent_)
        if (node == &ancestor)
            return true;

    return false;
}
