#include <blackboard/app/editor/stroke/trail.hpp>

#include <algorithm>
#include <string>

#include <raymath.h>
#include <rlgl.h>

#include <blackboard/rendering/effects/shaders.hpp>




using
bb::rendering::Shaders,
bb::editor::Trail;




Trail::Trail() noexcept :
    effect_(LoadShaderFromMemory(Shaders::RoundedRectangleVertex,
        (std::string("#version 330\n#define NODE_COUNT ") + std::to_string(Body::NodeCount) +
        "\n#define MAX_SAMPLES " + std::to_string(MaxSamples) + R"(

uniform vec3 u_samples[MAX_SAMPLES]; // xy = position, z = radius.
uniform int u_sample_count;
uniform vec4 u_trail_color;

uniform int u_draw_body;
uniform vec2 u_position;
uniform float u_radii[NODE_COUNT];
uniform vec4 u_color;
uniform vec4 u_outline_color;
uniform float u_outline_thickness;

in vec2 vertex_local_position;
out vec4 out_color;


float membrane_radius(vec2 position)
{
    float angle = atan(position.y, position.x == 0.0 ? 1e-8 : position.x);
    float node = angle * (float(NODE_COUNT) / 6.28318530718);
    int index = int(floor(node)) + NODE_COUNT;
    float t = fract(node);

    // Periodic Catmull–Rom interpolation keeps the membrane smooth across nodes.
    float p0 = u_radii[(index - 1) % NODE_COUNT];
    float p1 = u_radii[index % NODE_COUNT];
    float p2 = u_radii[(index + 1) % NODE_COUNT];
    float p3 = u_radii[(index + 2) % NODE_COUNT];
    return p1 + 0.5 * t * (p2 - p0 + t * (2.0 * p0 - 5.0 * p1 + 4.0 * p2 - p3
        + t * (3.0 * (p1 - p2) + p3 - p0)));
}


vec4 sample_body(vec2 position, out float coverage)
{
    float distance_to_edge = length(position) - membrane_radius(position);
    float half_pixel = max(0.5 * fwidth(distance_to_edge), 1e-5);
    coverage = 1.0 - smoothstep(-half_pixel, half_pixel, distance_to_edge);

    float inner_distance = distance_to_edge + max(u_outline_thickness, 0.0);
    float fill_coverage = 1.0 - smoothstep(-half_pixel, half_pixel, inner_distance);
    float fill_alpha = fill_coverage * u_color.a;
    float outline_alpha = (coverage - fill_coverage) * u_outline_color.a;
    return vec4(u_color.rgb * fill_alpha + u_outline_color.rgb * outline_alpha, fill_alpha + outline_alpha);
}


// Minimize distance to the center minus radius along a linearly tapered segment.
float segment_coverage(vec2 position, vec3 first, vec3 last, float pixel)
{
    float reach = max(first.z, last.z) + pixel;
    if (any(lessThan(position, min(first.xy, last.xy) - reach)) ||
        any(greaterThan(position, max(first.xy, last.xy) + reach)))
        return 0.0;

    vec2 delta = last.xy - first.xy;
    float span = length(delta);
    float radius_change = last.z - first.z;
    float t;
    if (span <= abs(radius_change))
        t = radius_change >= 0.0 ? 1.0 : 0.0; // The larger end already contains the sweep.
    else
    {
        vec2 direction = delta / span;
        vec2 offset = position - first.xy;
        float along = dot(offset, direction);
        float across = abs(direction.x * offset.y - direction.y * offset.x);
        float slope = radius_change / span;
        t = clamp((along + across * slope / sqrt(max(1.0 - slope * slope, 1e-6))) / span, 0.0, 1.0);
    }

    vec3 closest = mix(first, last, t);
    float distance_to_edge = distance(position, closest.xy) - closest.z;
    float edge = 1.0 - smoothstep(-0.5 * pixel, 0.5 * pixel, distance_to_edge);
    return edge * smoothstep(0.0, pixel, closest.z); // Fade the tip out as it becomes subpixel.
}


void main()
{
    float body_coverage = 0.0;
    vec4 body = vec4(0.0); // Premultiplied until the final output.
    if (u_draw_body != 0)
        body = sample_body(vertex_local_position, body_coverage);

    vec2 position = vertex_local_position + u_position;
    float pixel = length(dFdx(vertex_local_position));
    float trail_coverage = 0.0;
    for (int i = 1; i < u_sample_count && body_coverage < 1.0 && trail_coverage < 1.0; ++i)
        trail_coverage = max(trail_coverage, segment_coverage(position, u_samples[i - 1], u_samples[i], pixel));

    // Coverage partitions the pixel; material opacity must not reveal the trail under the body.
    float trail_alpha = u_trail_color.a * trail_coverage * (1.0 - body_coverage);
    float alpha = body.a + trail_alpha;
    if (alpha <= 0.0)
        discard;

    vec3 premultiplied = body.rgb + u_trail_color.rgb * trail_alpha;
    out_color = vec4(premultiplied / alpha, alpha);
}
)").c_str()))
{
}




void Trail::update(const Vector2 position, const float radius) noexcept
{
    if (!emit || radius <= 0)
    {
        clear();
        return;
    }

    for (auto& point : points_)
        point.radius = std::max(0.0f, point.radius * (1.0f - fraction_decay) - decay);

    const auto first_live = std::find_if(points_.begin(), points_.end(),
        [](const Point& point) { return point.radius > 0; });
    // Keep one zero-radius anchor for the taper or the next movement from rest.
    const auto tail = first_live == points_.begin() ? first_live : first_live - 1;
    points_.erase(points_.begin(), tail);

    // Refreshing the head at rest would keep the final segment visible indefinitely.
    if (!points_.empty() && Vector2DistanceSqr(points_.back().position, position) == 0)
        return;

    if (points_.size() == MaxPoints)
        points_.erase(points_.begin());

    points_.push_back({ position, radius });
}




int Trail::sample_curve(std::array<Vector3, MaxSamples>& samples) const noexcept
{
    Vector3 previous{ points_.front().position.x, points_.front().position.y, 0 };
    int count = 0;
    samples[count++] = previous;

    for (size_t i = 1; i + 1 < points_.size(); ++i)
    {
        const Point& point = points_[i];
        const Point& next_point = points_[i + 1];
        const Vector3 control{ point.position.x, point.position.y, point.radius };
        const Vector3 next{ next_point.position.x, next_point.position.y, next_point.radius };
        const Vector3 start = Vector3Lerp(previous, control, 0.5f);
        const Vector3 end = Vector3Lerp(control, next, 0.5f);

        // Round each corner between the midpoints of its neighboring segments.
        if (i == 1)
            samples[count++] = start;

        for (int step = 1; step <= CurveSteps; ++step)
        {
            const float t = (float)step / CurveSteps;
            samples[count++] = Vector3Lerp(Vector3Lerp(start, control, t), Vector3Lerp(control, end, t), t);
        }

        previous = control;
    }

    const Point& head = points_.back();
    samples[count++] = { head.position.x, head.position.y, head.radius };
    return count;
}


void Trail::draw() noexcept
{
    draw_path(nullptr);
}


void Trail::draw_with_body(const Body& body) noexcept
{
    draw_path(body.extent > 0 ? &body : nullptr);
}


void Trail::draw_path(const Body* body) noexcept
{
    const bool draw_trail = points_.size() >= 2 && color.a > 0;
    if (!body && !draw_trail)
        return;

    std::array<Vector3, MaxSamples> samples;
    const int count = draw_trail ? sample_curve(samples) : 0;

    const Vector2 origin = body ? body->position : points_.front().position;
    const float extent = body ? body->extent : 0;
    Vector2 low = { origin.x - extent, origin.y - extent };
    Vector2 high = { origin.x + extent, origin.y + extent };
    for (int i = 0; i < count; ++i)
    {
        const auto& [x, y, radius] = samples[i];
        low = { std::min(low.x, x - radius), std::min(low.y, y - radius) };
        high = { std::max(high.x, x + radius), std::max(high.y, y + radius) };
    }

    // Pad the draw bounds by one screen pixel to include the outside AA fringe.
    const Matrix view = rlGetMatrixModelview();
    const float padding = 1.0f / Vector2Length({ view.m0, view.m1 });

    effect_.enable();
    sample_count_.set_value_and_update(count);
    if (draw_trail)
    {
        SetShaderValueV(effect_.shader(), samples_location_, samples.data(), SHADER_UNIFORM_VEC3, count);
        color_uniform_.set_value_and_update(color);
    }

    body_position_.set_value_and_update(origin);
    draw_body_.set_value_and_update(body != nullptr);
    if (body)
    {
        SetShaderValueV(effect_.shader(), radii_location_, body->radii.data(), SHADER_UNIFORM_FLOAT, Body::NodeCount);
        body_color_.set_value_and_update(body->color);
        outline_color_.set_value_and_update(body->outline_color);
        outline_thickness_.set_value_and_update(body->outline_thickness);
    }

    DrawRectangleRec({ low.x - padding, low.y - padding, high.x - low.x + 2 * padding, high.y - low.y + 2 * padding }, WHITE);
    effect_.disable();
}
