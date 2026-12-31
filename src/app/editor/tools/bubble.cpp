#include <blackboard/app/editor/tools/bubble.hpp>

#include <blackboard/draw.hpp>




using bb::editor::Bubble;




Bubble::Bubble(const Camera2D& camera, const float thickness) noexcept :
    camera(camera),

    half_thickness(thickness, 0.15, 40),
    stretch(0, 0.01, 30),
    outline_thickness(2, 5),

    color(WHITE, 5),
    outline_color(WHITE, 5)
{
    stretch.max = 45;
    trail.decay = 0.8;
    trail.fraction_decay = 0.5;
}




void Bubble::update() noexcept
{
    last_position_ = position_;
    position_ = target;

    update_thickness();
    update_stretch();
    update_color();
    update_trail();
    update_effect();
}


void Bubble::update_trail() noexcept
{
    // Anchor the head inside the cursor's unstretched silhouette, not its AA fringe.
    const float radius = (half_thickness - effect_.antialiasing) * 0.85f;
    trail.color = color;
    trail.update(position_, radius);
}


void Bubble::update_thickness() noexcept
{
    half_thickness.update();
}


void Bubble::update_stretch() noexcept
{
    const float speed = Vector2Length(velocity());
    const float new_stretch = speed * StretchSpeedFactor;

    stretch = new_stretch;
    stretch.update();
}


void Bubble::update_color() noexcept
{
    color.update();
    outline_color.update();
}


void Bubble::update_effect() noexcept
{
    effect_.position = position_;
    effect_.size = { half_thickness * 2, half_thickness * 2 };
    effect_.outline_thickness = outline_thickness;
    effect_.color = color;
    effect_.outline_color = outline_color;

    effect_.update();
}




void Bubble::draw() noexcept
{
    const Vector2 velocity = this->velocity();
    const Vector2 direction = Vector2Normalize(velocity);
    const float direction_length = Vector2Length(velocity);

    const float rotation = direction_length > 1 ? atan2f(direction.y, direction.x) : last_rotation_;
    last_rotation_ = rotation;

    effect_.rotation.set_value_and_update(rotation);
    if (!trail.draw_with_body(effect_, stretch))
        Draw::sdf_stretched_ellipse(stretch, effect_);
}
