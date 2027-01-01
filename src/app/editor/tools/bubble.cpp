#include <blackboard/app/editor/tools/bubble.hpp>

#include <cmath>

#include <algorithm>

#include <rlgl.h>




using bb::editor::Bubble;




Bubble::Bubble(const Camera2D& camera, const float thickness) noexcept :
    camera(camera),

    half_thickness(thickness, 0.15, 40),
    outline_thickness(2, 5),

    color(WHITE, 5),
    outline_color(WHITE, 5)
{
    for (int i = 0; i < NodeCount; ++i)
    {
        const float angle = 2 * PI * (float)i / NodeCount;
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

    // Ignore camera round-trip error so a stationary pointer cannot drive the springs or extend the trail.
    constexpr float MinimumScreenMovement = 0.01f;
    const Vector2 screen_position = GetWorldToScreen2D(position_, camera);
    Vector2 screen_delta = screen_position - screen_position_;
    if (Vector2LengthSqr(screen_delta) >= MinimumScreenMovement * MinimumScreenMovement)
        screen_position_ = screen_position;
    else
        screen_delta = { };

    update_thickness();
    update_color();
    update_motion(screen_delta, GetFrameTime());
    update_contour();
    update_trail();
}


void Bubble::update_trail() noexcept
{
    // Keep the head inside even when part of the membrane compresses.
    const float radius = minimum_radius_ * 0.85f;
    trail.color = color;
    trail.update(screen_position_, radius);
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


void Bubble::update_motion(const Vector2 screen_delta, const float dt) noexcept
{
    if (dt <= 0)
        return;

    const Vector2 screen_velocity = screen_delta / dt;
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
    float area_scale = 0;
    for (int i = 0; i < NodeCount; ++i)
    {
        const float radius = 1 + nodes_[i].displacement;
        radii_[i] = radius;
        area_scale += radius * radius;
    }

    // Polar area is proportional to the mean squared radius, not the mean radius.
    const float scale = std::max(0.0f, (float)half_thickness) / std::sqrt(area_scale / NodeCount);
    for (float& radius : radii_)
        radius *= scale;

    minimum_radius_ = extent_ = radii_.front();
    for (int i = 0; i < NodeCount; ++i)
    {
        const float radius = radii_[i];
        const float tangent = (radii_[(i + 1) % NodeCount] - radii_[(i + NodeCount - 1) % NodeCount]) / 6;
        // The equivalent Bézier control points bound the shader's Catmull–Rom curve.
        minimum_radius_ = std::min(minimum_radius_, radius - std::abs(tangent));
        extent_ = std::max(extent_, radius + std::abs(tangent));
    }
}


Rectangle Bubble::bounding_box() const noexcept
{
    return { position_.x - extent_, position_.y - extent_, extent_ * 2, extent_ * 2 };
}




void Bubble::draw() noexcept
{
    std::array<Vector3, Trail::MaxSamples> buffer;
    const auto samples = trail.sample_curve(buffer);
    if (extent_ <= 0 && samples.empty())
        return;

    Vector2 low = { position_.x - extent_, position_.y - extent_ };
    Vector2 high = { position_.x + extent_, position_.y + extent_ };
    if (!samples.empty())
    {
        // Reproject the cursor trail with the same canvas camera used to position the body.
        const Matrix screen_to_world = MatrixInvert(GetCameraMatrix2D(camera));
        for (auto& [x, y, radius] : samples)
        {
            const Vector2 point = Vector2Transform({ x, y }, screen_to_world);
            x = point.x;
            y = point.y;
            low = { std::min(low.x, x - radius), std::min(low.y, y - radius) };
            high = { std::max(high.x, x + radius), std::max(high.y, y + radius) };
        }
    }

    // Use the active view for the AA fringe, including when rendering to a Vanish texture.
    const Matrix view = rlGetMatrixModelview();
    const float padding = 1.0f / Vector2Length({ view.m0, view.m1 });
    const std::span<const float> radii = extent_ > 0 ? std::span<const float>{ radii_ } : std::span<const float>{ };

    effect_.enable();
    effect_.set_body(position_, radii, color, outline_color, outline_thickness);
    effect_.set_trail(samples, trail.color);
    DrawRectangleRec({ low.x - padding, low.y - padding, high.x - low.x + 2 * padding, high.y - low.y + 2 * padding }, WHITE);
    effect_.disable();
}
