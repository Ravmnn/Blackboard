#include <blackboard/rendering/effects/bubble.hpp>

#include <string>

#include <blackboard/rendering/effects/shaders.hpp>




using
bb::rendering::Shaders,
bb::rendering::BubbleEffect;




BubbleEffect::BubbleEffect(const int node_count, const int max_samples) noexcept :
    Effect(LoadShaderFromMemory(Shaders::RoundedRectangleVertex,
        (std::string("#version 330\n#define NODE_COUNT ") + std::to_string(node_count) +
        "\n#define MAX_SAMPLES " + std::to_string(max_samples) + Shaders::BubbleFragment).c_str())),

    radii_location_(GetShaderLocation(shader(), "u_radii[0]")),
    samples_location_(GetShaderLocation(shader(), "u_samples[0]")),
    draw_body_(shader(), "u_draw_body", 0),
    position_(shader(), "u_position", { }),
    color_(shader(), "u_color", WHITE),
    outline_color_(shader(), "u_outline_color", WHITE),
    outline_thickness_(shader(), "u_outline_thickness", 0),
    sample_count_(shader(), "u_sample_count", 0),
    trail_color_(shader(), "u_trail_color", WHITE)
{}




void BubbleEffect::set_body(const Vector2 position, const std::span<const float> radii,
    const Color color, const Color outline_color, const float outline_thickness) noexcept
{
    position_.set_value_and_update(position);
    draw_body_.set_value_and_update(!radii.empty());
    if (radii.empty())
        return;

    SetShaderValueV(shader(), radii_location_, radii.data(), SHADER_UNIFORM_FLOAT, (int)radii.size());
    color_.set_value_and_update(color);
    outline_color_.set_value_and_update(outline_color);
    outline_thickness_.set_value_and_update(outline_thickness);
}


void BubbleEffect::set_trail(const std::span<const Vector3> samples, const Color color) noexcept
{
    sample_count_.set_value_and_update((int)samples.size());
    if (samples.empty())
        return;

    SetShaderValueV(shader(), samples_location_, samples.data(), SHADER_UNIFORM_VEC3, (int)samples.size());
    trail_color_.set_value_and_update(color);
}
