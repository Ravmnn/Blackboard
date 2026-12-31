#include <blackboard/app/editor/effects/native_shaders.hpp>




using bb::editor::Shaders;




const char* const Shaders::StrokeVertex = R"(
#version 330


uniform mat4 u_mvp;
uniform float u_camera_zoom;
uniform float u_selection_border;


layout(location = 0) in vec2 vertex_position;
layout(location = 1) in vec4 vertex_color;
layout(location = 2) in float vertex_thickness;
layout(location = 3) in float vertex_border_distance;
layout(location = 4) in vec2 vertex_span_position;
layout(location = 5) in vec2 vertex_span_axis;
layout(location = 6) in vec3 vertex_span_dimensions;
layout(location = 7) in vec4 vertex_span_end_color;


out vec4 color;
out float thickness;
out float border_distance;
out vec2 span_position;
flat out vec3 span_dimensions;
flat out vec4 span_end_color;


void main()
{
    vec2 position = vertex_position;
    span_position = vertex_span_position;
    if (vertex_span_dimensions.x >= 0.0)
    {
        // Leave a screen pixel around the span for partial coverage outside its boundary.
        vec2 padding = sign(span_position) * (1.0 + u_selection_border) / u_camera_zoom;
        vec2 axis = vertex_span_axis;
        position += axis * padding.x + vec2(-axis.y, axis.x) * padding.y;
        span_position += padding;
    }
    gl_Position = u_mvp * vec4(position, 0.0, 1.0);
    color = vertex_color;
    thickness = vertex_thickness;
    border_distance = vertex_border_distance;
    span_dimensions = vertex_span_dimensions;
    span_end_color = vertex_span_end_color;
}
)";




const char* const Shaders::StrokeFragment = R"(
#version 330


uniform float u_camera_zoom;
uniform float u_smoothness;
uniform float u_smoothness_min;
uniform float u_smoothness_max;
uniform float u_smoothness_thickness_influence;
uniform int u_fade;
uniform int u_write_coverage;
uniform float u_selection_border;


in vec4 color;
in float thickness;
in float border_distance;
in vec2 span_position;
flat in vec3 span_dimensions;
flat in vec4 span_end_color;


out vec4 out_color;


float swept_distance(vec2 point, vec3 dimensions)
{
    float span_length = dimensions.x;
    float start_radius = dimensions.y;
    float end_radius = dimensions.z;
    float radius_difference = start_radius - end_radius;
    vec2 end_offset = point - vec2(span_length, 0.0);
    if (span_length <= abs(radius_difference))
        return radius_difference >= 0.0 ? length(point) - start_radius : length(end_offset) - end_radius;

    float slope = radius_difference / span_length;
    float perpendicular = sqrt(1.0 - slope * slope);
    float across = abs(point.y);
    float tangent_position = perpendicular * point.x - slope * across;
    if (tangent_position < 0.0)
        return length(point) - start_radius;
    if (tangent_position > perpendicular * span_length)
        return length(end_offset) - end_radius;

    return perpendicular * across + slope * point.x - start_radius;
}


void main()
{
    vec4 ink = color;
    float fade = 1.0;
    if (span_dimensions.x >= 0.0)
    {
        float t = clamp(span_position.x / max(span_dimensions.x, 0.0001), 0.0, 1.0);
        float radius = mix(span_dimensions.y, span_dimensions.z, t);
        bool is_disk = span_dimensions.x <= abs(span_dimensions.y - span_dimensions.z);
        if (is_disk)
            radius = max(span_dimensions.y, span_dimensions.z);

        float radius_px = radius * u_camera_zoom;
        float edge = 0.5 - swept_distance(span_position, span_dimensions) * u_camera_zoom;
        if (u_selection_border > 0.0)
        {
            float expanded_edge = edge + u_selection_border;
            if (expanded_edge <= 0.0)
                discard;

            // Resolve by distance, not ring opacity, so crossing spans hide internal borders.
            gl_FragDepth = 1.0 - clamp(expanded_edge / (u_selection_border + 1.0), 0.0, 1.0);
            float coverage = clamp(expanded_edge, 0.0, 1.0) - clamp(edge, 0.0, 1.0);
            out_color = vec4(0.0, 0.0, 0.0, coverage);
            return;
        }

        // A subpixel stroke has two edges within the filter, not half a pixel of ink at its center.
        fade = clamp(edge, 0.0, 1.0) - clamp(edge - 2.0 * radius_px, 0.0, 1.0);
        if (is_disk)
            fade = min(fade, 3.141593 * radius_px * radius_px);
        ink = mix(color, span_end_color, t);
    }
    else
    {
        float thickness_influence = thickness / u_smoothness_thickness_influence;
        float final_smoothness = (u_smoothness / u_camera_zoom) / thickness_influence;
        final_smoothness = clamp(final_smoothness, u_smoothness_min, u_smoothness_max);
        fade = final_smoothness > 0.0 ? smoothstep(0.0, final_smoothness, border_distance) : 1.0;
    }

    if (u_fade >= 1)
        fade /= 1.5;

    float alpha = ink.a * fade;
    if (alpha <= 0.0)
        discard;

    if (u_write_coverage != 0)
    {
        gl_FragDepth = 1.0 - alpha;
        out_color = vec4(ink.rgb * alpha, alpha);
    }
    else
    {
        gl_FragDepth = gl_FragCoord.z;
        out_color = vec4(ink.rgb, alpha);
    }
}
)";








const char* const Shaders::StrokeSelectionFragment = R"(
#version 330


uniform float u_time;
uniform vec2 u_resolution;

uniform float u_spacing;
uniform float u_speed;
uniform float u_thickness;
uniform float u_smoothness;
uniform vec4 u_color;
uniform vec4 u_background_color;
uniform int u_compose_stroke;
uniform sampler2D texture0;


in vec2 fragTexCoord;
in vec4 fragColor;
out vec4 out_color;


void main()
{
    vec2 uv = gl_FragCoord.xy;

    float line = (uv.x - uv.y) + u_time * u_speed;
    float pattern = mod(line, u_spacing);
    pattern = min(pattern, u_spacing - pattern);
    float normalized_dist = smoothstep(u_thickness - u_smoothness, u_thickness, pattern);

    float color_factor = mix(0.0, 1.0, 1 - normalized_dist);

    vec4 final_color = mix(u_background_color, u_color, color_factor);

    if (u_compose_stroke != 0)
    {
        float alpha = final_color.a * texture(texture0, fragTexCoord).a;
        out_color = vec4(final_color.rgb * alpha, alpha) * fragColor;
    }
    else
        out_color = final_color;
}
)";








const char* const Shaders::DotPatternVertex = R"(
#version 330


in vec3 vertexPosition;
in vec2 vertexTexCoord;
in vec4 vertexColor;

uniform mat4 mvp;


out vec2 worldPos;


void main()
{
    worldPos = vertexPosition.xy;
    gl_Position = mvp * vec4(vertexPosition, 1.0);
}
)";




const char* const Shaders::DotPatternFragment = R"(
#version 330


uniform float u_spacing;
uniform float u_alt_spacing;

uniform float u_radius;
uniform float u_alt_radius;

uniform float u_alpha_factor;
uniform float u_alt_alpha_factor;

uniform float u_soft_outline_thickness;

uniform vec4 u_color;
uniform vec4 u_alt_color;
uniform vec4 u_background_color;


in vec2 worldPos;

out vec4 out_color;


void main()
{
    vec2 uv = worldPos;

    vec2 cell = mod(uv, u_spacing) - u_spacing * 0.5;
    float dist = length(cell);

    vec2 alt_cell = mod(uv, u_alt_spacing) - u_spacing * 0.5;
    float alt_dist = length(alt_cell);

    float alpha = 1.0 - smoothstep(u_radius - u_soft_outline_thickness, u_radius + u_soft_outline_thickness, dist);
    float alt_alpha = 1.0 - smoothstep(u_alt_radius - u_soft_outline_thickness, u_alt_radius + u_soft_outline_thickness, alt_dist);

    alpha *= u_alpha_factor;
    alt_alpha *= u_alt_alpha_factor;

    vec3 final_color = u_background_color.rgb;

    if (alt_alpha > 0.001)
        final_color = mix(u_background_color, u_alt_color, alt_alpha).rgb;

    else if (alpha > 0.001)
        final_color = mix(u_background_color, u_color, alpha).rgb;

    out_color = vec4(final_color, 1.0);
}
)";
