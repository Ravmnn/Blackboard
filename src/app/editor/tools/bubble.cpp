#include <blackboard/app/editor/tools/bubble.hpp>

#include <cmath>

#include <algorithm>




using bb::editor::Bubble;




Bubble::Bubble(const Camera2D& camera, const float thickness) noexcept :
    camera(camera),

    half_thickness(thickness, 0.15, 40),
    outline_thickness(2, 5),

    color(WHITE, 5),
    outline_color(WHITE, 5)
{
    for (int i = 0; i < Trail::Body::NodeCount; ++i)
    {
        const float angle = 2 * PI * (float)i / Trail::Body::NodeCount;
        nodes_[i].direction = { std::cos(angle), std::sin(angle) };
    }

    trail.decay = 0.8;
    trail.fraction_decay = 0.5;

    physics.damping = 20;
    physics.max_deformation = 0.15;
    physics.inertia = 15;
    physics.reference_speed = 900;

    update_contour();
}




void Bubble::update() noexcept
{
    if (!initialized_)
        reset_motion(target);

    last_position_ = position_;
    position_ = target;

    update_thickness();
    update_color();
    update_motion(GetFrameTime());
    update_contour();
    update_trail();
}


void Bubble::update_trail() noexcept
{
    // Keep the head inside even when part of the membrane compresses.
    const float radius = minimum_radius_ * 0.85f;
    trail.color = color;
    trail.update(position_, radius);
}


void Bubble::update_thickness() noexcept
{
    half_thickness.update();
}


void Bubble::update_color() noexcept
{
    color.update();
    outline_color.update();
}




void Bubble::reset_motion(const Vector2 position) noexcept
{
    target = last_position_ = position_ = position;
    screen_position_ = GetWorldToScreen2D(position, camera);
    flow_ = { };
    initialized_ = true;

    for (Node& node : nodes_)
    {
        node.displacement = 0;
        node.speed = 0;
    }

    trail.clear();
    update_contour();
}


void Bubble::update_motion(const float dt) noexcept
{
    if (dt <= 0)
        return;

    // Measure motion on screen so zooming or panning alone does not excite the springs.
    const Vector2 screen_position = GetWorldToScreen2D(position_, camera);
    const Vector2 screen_velocity = (screen_position - screen_position_) / dt;
    screen_position_ = screen_position;

    constexpr int NodeCount = Trail::Body::NodeCount;
    const float reference_speed = std::max(physics.reference_speed, 1.0f);
    const Vector2 drive = screen_velocity / std::max(reference_speed, Vector2Length(screen_velocity));
    const float stiffness = std::clamp(physics.stiffness, 1.0f, 2000.0f);
    const float damping = std::clamp(physics.damping, 0.0f, 120.0f);
    const float tension = std::clamp(physics.surface_tension, 0.0f, 2000.0f);
    const float inertia = std::clamp(physics.inertia, 0.0f, 60.0f);
    const float deformation = std::clamp(physics.max_deformation, 0.0f, 0.65f);

    // Limit catch-up after a stall and use small steps even at low frame rates.
    const float elapsed = std::min(dt, 0.1f);
    const int steps = (int)std::ceil(elapsed * 240);
    const float step = elapsed / (float)steps;
    const float smoothing = 1.0f - std::exp(-step * 40.0f);
    const float velocity_decay = std::exp(-step * damping);

    for (int substep = 0; substep < steps; ++substep)
    {
        const Vector2 change = (drive - flow_) * smoothing;
        flow_ += change;
        const Vector2 direction = Vector2Rotate(Vector2Normalize(flow_), -camera.rotation * DEG2RAD);
        const Vector2 impulse = Vector2Rotate(change, -camera.rotation * DEG2RAD) * (inertia * deformation);
        const float strength = Vector2Length(flow_) * deformation;

        for (int i = 0; i < NodeCount; ++i)
        {
            Node& node = nodes_[i];
            const float alignment = Vector2DotProduct(node.direction, direction);
            const float along_squared = alignment * alignment;
            // Stretch along the motion with a rounder leading edge and a fuller wake.
            const float rest = strength * (0.85f * (2 * along_squared - 1) - 0.15f * alignment * (4 * along_squared - 3));
            const float adjacent = nodes_[(i + NodeCount - 1) % NodeCount].displacement + nodes_[(i + 1) % NodeCount].displacement;
            const float force = stiffness * (rest - node.displacement) + tension * (adjacent - 2 * node.displacement);
            node.speed = (node.speed + force * step - Vector2DotProduct(impulse, node.direction)) * velocity_decay;
        }

        // Integrate only after all forces have seen the same contour.
        for (Node& node : nodes_)
        {
            const float next = node.displacement + node.speed * step;
            node.displacement = std::clamp(next, -deformation, deformation);
            if (next != node.displacement)
                node.speed = 0;
        }
    }
}




void Bubble::update_contour() noexcept
{
    constexpr int NodeCount = Trail::Body::NodeCount;
    float area_scale = 0;
    for (int i = 0; i < NodeCount; ++i)
    {
        const float radius = 1 + nodes_[i].displacement;
        body_.radii[i] = radius;
        area_scale += radius * radius;
    }

    // Polar area is proportional to the mean squared radius, not the mean radius.
    const float scale = std::max(0.0f, (float)half_thickness) / std::sqrt(area_scale / NodeCount);
    for (float& radius : body_.radii)
        radius *= scale;

    minimum_radius_ = body_.extent = body_.radii.front();
    for (int i = 0; i < NodeCount; ++i)
    {
        const float radius = body_.radii[i];
        const float tangent = (body_.radii[(i + 1) % NodeCount] - body_.radii[(i + NodeCount - 1) % NodeCount]) / 6;
        // The equivalent Bézier control points bound the shader's Catmull–Rom curve.
        minimum_radius_ = std::min(minimum_radius_, radius - std::abs(tangent));
        body_.extent = std::max(body_.extent, radius + std::abs(tangent));
    }

    body_.position = position_;
    body_.color = color;
    body_.outline_color = outline_color;
    body_.outline_thickness = outline_thickness;
}


Rectangle Bubble::bounding_box() const noexcept
{
    const float extent = body_.extent;
    return { position_.x - extent, position_.y - extent, extent * 2, extent * 2 };
}




void Bubble::draw() noexcept
{
    trail.draw_with_body(body_);
}
