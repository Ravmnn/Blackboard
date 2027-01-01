#include <blackboard/rendering/effects/shaders.hpp>




using bb::rendering::Shaders;




const char* const Shaders::RoundedRectangleVertex = R"(
#version 330


uniform mat4 mvp;

uniform vec2 u_position;
uniform vec2 u_size;


in vec3 vertexPosition;

out vec2 vertex_local_position;


void main()
{
    vertex_local_position = vertexPosition.xy - u_position;
    gl_Position = mvp * vec4(vertexPosition, 1.0);
}
)";




const char* const Shaders::RoundedRectangleFragment = R"(
#version 330


uniform vec2 u_size;
uniform float u_radius;
uniform vec4 u_color;
uniform vec4 u_outline_color;
uniform float u_outline_thickness;
uniform float u_antialiasing;
uniform int u_outline_only;
uniform int u_fill_only;


in vec2 vertex_local_position;
out vec4 out_color;


float sd_rounded_box(vec2 p, vec2 half_size, float radius)
{
    vec2 q = abs(p) - half_size + radius;
    return min(max(q.x, q.y), 0.0) + length(max(q, 0.0)) - radius;
}


void main()
{
    if (u_radius == 0.0 && u_outline_thickness == 0.0)
    {
        if (u_outline_only >= 1 || u_color.a <= 0.001)
            discard;

        out_color = u_color; // The quad already defines coverage; fading its edges creates seams between adjacent fills.
        return;
    }

    vec2 half_size = u_size / 2.0;
    float d = sd_rounded_box(vertex_local_position, half_size - u_antialiasing, u_radius);
    float aa = max(fwidth(d) * u_antialiasing, 0.0001);


    float outer_coverage = 1.0 - smoothstep(0.0, aa, d);

    float d_inner = d + u_outline_thickness;
    float inner_coverage = 1.0 - smoothstep(0.0, aa, d_inner);

    float ring_alpha = clamp(outer_coverage - inner_coverage, 0.0, 1.0);
    float outline_mix = 1.0 - inner_coverage; // 0 = fill, 1 = outline

    vec3 rgb;
    float alpha;

    if (u_outline_only >= 1)
    {
        rgb = u_outline_color.rgb;
        alpha = ring_alpha * u_outline_color.a;
    }
    else if (u_fill_only >= 1)
    {
        rgb = u_color.rgb;
        alpha = inner_coverage * u_color.a;
    }
    else
    {
        rgb = mix(u_color.rgb, u_outline_color.rgb, outline_mix);
        alpha = outer_coverage * mix(u_color.a, u_outline_color.a, outline_mix);
    }

    out_color = vec4(rgb, alpha);

    if (out_color.a <= 0.001)
        discard;
}
)";








const char* const Shaders::EllipseSampling = R"(
uniform vec2 u_size;
uniform float u_rotation; // in radians
uniform vec4 u_color;
uniform vec4 u_outline_color;
uniform float u_outline_thickness;
uniform float u_antialiasing;
uniform int u_outline_only;
uniform int u_fill_only;


// fast, but not the best
float sd_ellipse_approx(vec2 p, vec2 ab)
{
    float k0 = length(p / ab);
    float k1 = length(p / (ab * ab));
    return k0 * (k0 - 1.0) / max(k1, 1e-6);
}


mat2 rotate(float a)
{
    float c = cos(a), s = sin(a);
    return mat2(c, -s, s, c);
}


vec4 sample_ellipse(vec2 local_position, out float outer_coverage)
{
    vec2 ab = max(u_size / 2.0 - u_antialiasing, vec2(1e-4));

    float d = sd_ellipse_approx(rotate(u_rotation) * local_position, ab);
    float aa = max(fwidth(d) * u_antialiasing, 1e-4);
    outer_coverage = 1.0 - smoothstep(0.0, aa, d);

    float d_inner = d + u_outline_thickness;
    float inner_coverage = 1.0 - smoothstep(0.0, aa, d_inner);

    float ring_alpha = clamp(outer_coverage - inner_coverage, 0.0, 1.0);
    float outline_mix = 1.0 - inner_coverage; // 0 = fill, 1 = outline

    vec3 rgb;
    float alpha;

    if (u_outline_only >= 1)
    {
        rgb = u_outline_color.rgb;
        alpha = ring_alpha * u_outline_color.a;
    }
    else if (u_fill_only >= 1)
    {
        rgb = u_color.rgb;
        alpha = inner_coverage * u_color.a;
    }
    else
    {
        rgb = mix(u_color.rgb, u_outline_color.rgb, outline_mix);
        alpha = outer_coverage * mix(u_color.a, u_outline_color.a, outline_mix);
    }

    return vec4(rgb, alpha);
}
)";




const char* const Shaders::BubbleFragment = R"(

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
)";
