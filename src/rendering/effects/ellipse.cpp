#include <blackboard/rendering/effects/ellipse.hpp>

#include <string>

#include <blackboard/rendering/effects/shaders.hpp>




using
bb::rendering::Shaders,
bb::rendering::EllipseEffect;




EllipseEffect::EllipseEffect() noexcept :
    EllipseEffect(LoadShaderFromMemory(Shaders::RoundedRectangleVertex,
        (std::string("#version 330\n") + Shaders::EllipseSampling + R"(
in vec2 vertex_local_position;
out vec4 out_color;

void main()
{
    float coverage;
    out_color = sample_ellipse(vertex_local_position, coverage);
    if (out_color.a <= 0.01)
        discard;
}
)").c_str()))
{}


EllipseEffect::EllipseEffect(const Shader& program) noexcept :
    rendering::Effect(program),

    position(shader(), "u_position", {}),
    size(shader(), "u_size", { 10, 10}),
    rotation(shader(), "u_rotation", 0),
    color(shader(), "u_color", WHITE),
    outline_color(shader(), "u_outline_color", WHITE),
    outline_thickness(shader(), "u_outline_thickness", 0),
    antialiasing(shader(), "u_antialiasing", 2),
    outline_only(shader(), "u_outline_only", 0),
    fill_only(shader(), "u_fill_only", 0)
{}




void EllipseEffect::update() noexcept
{
    Effect::update();

    position.update();
    size.update();
    rotation.update();
    color.update();
    outline_color.update();
    outline_thickness.update();
    antialiasing.update();
    outline_only.update();
    fill_only.update();
}
