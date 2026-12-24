#include <blackboard/editor/stroke/stroke_renderer_gl.hpp>

#include <rlgl.h>

#include <blackboard/window.hpp>
#include <blackboard/editor/stroke/stroke_mesh_gl_builder.hpp>




using bb::editor::StrokeRendererGL;




StrokeRendererGL::StrokeRendererGL() noexcept
{
    coverage_.clear_on_enable = false;
    color_.clear_on_enable = false;
}




void StrokeRendererGL::update() noexcept
{
    if (!Window::resized())
        return;

    coverage_.resize(Window::size());
    color_.resize(Window::size());

    if (stroke_coverage_)
        stroke_coverage_->resize(coverage_.resolution());
}




void StrokeRendererGL::draw_composition() const noexcept
{
    coverage_.draw_y_inverted_texture_full();

    rlSetBlendFactorsSeparate(RL_ONE, RL_ZERO, RL_ZERO, RL_ONE, RL_FUNC_ADD, RL_FUNC_ADD);
    BeginBlendMode(BLEND_CUSTOM_SEPARATE);
    color_.draw_y_inverted_texture_full();
    EndBlendMode();
}


void StrokeRendererGL::clear_composition() noexcept
{
    coverage_.clear();
    color_.clear();
}




void StrokeRendererGL::draw_stroke_mesh(const StrokeMesh& mesh) noexcept
{
    draw_stroke_mesh_gl(*StrokeMeshGLBuilder().build(mesh));
}


void StrokeRendererGL::draw_stroke_mesh_gl(StrokeMeshGL& mesh) noexcept
{
    const bool should_fade = mesh.source && mesh.source->fade;

    if (should_fade || mesh.has_translucent_vertices())
        compose_translucent_stroke_coverage(mesh, should_fade);
    else
        draw_stroke_mesh_gl_coverage(mesh);

    draw_stroke_mesh_gl_color(mesh);
}




void StrokeRendererGL::draw_stroke_mesh_gl_coverage(StrokeMeshGL& mesh) noexcept
{
    rlSetBlendFactorsSeparate(RL_ZERO, RL_ZERO, RL_ONE, RL_ONE, RL_FUNC_ADD, RL_FUNC_ADD);
    BeginBlendMode(BLEND_CUSTOM_SEPARATE);

    coverage_.begin_render();
    draw_mesh(mesh, false);
    coverage_.end_render();

    EndBlendMode();
}


void StrokeRendererGL::compose_translucent_stroke_coverage(StrokeMeshGL& mesh, const bool should_fade) noexcept
{
    if (!stroke_coverage_)
        stroke_coverage_ = std::make_unique<rendering::TextureRenderer>(coverage_.resolution());

    // The body, caps and joins contribute at most one layer of coverage per stroke.
    rlSetBlendFactorsSeparate(RL_ZERO, RL_ZERO, RL_ONE, RL_ONE, RL_FUNC_ADD, RL_MAX);
    BeginBlendMode(BLEND_CUSTOM_SEPARATE);
    stroke_coverage_->begin_render();
    draw_mesh(mesh, false);
    stroke_coverage_->end_render();
    EndBlendMode();

    // Apply the eraser preview opacity once, then composite over earlier strokes.
    constexpr Color EraserPreviewTint = { 255, 255, 255, 170 };
    const Texture texture = stroke_coverage_->contents().texture;
    rlSetBlendFactorsSeparate(RL_ZERO, RL_ONE, RL_ONE, RL_ONE_MINUS_SRC_ALPHA, RL_FUNC_ADD, RL_FUNC_ADD);
    BeginBlendMode(BLEND_CUSTOM_SEPARATE);
    coverage_.begin_render();
    DrawTextureRec(texture, { 0, 0, (float)texture.width, (float)-texture.height }, {}, should_fade ? EraserPreviewTint : WHITE);
    coverage_.end_render();
    EndBlendMode();
}


void StrokeRendererGL::draw_stroke_mesh_gl_color(StrokeMeshGL& mesh) noexcept
{
    rlSetBlendFactorsSeparate(RL_ONE, RL_ZERO, RL_ZERO, RL_ZERO, RL_FUNC_ADD, RL_FUNC_ADD);
    BeginBlendMode(BLEND_CUSTOM_SEPARATE);

    color_.begin_render();
    draw_mesh(mesh, false);
    color_.end_render();

    EndBlendMode();
}




void StrokeRendererGL::draw_stroke_mesh_gl_immediate(StrokeMeshGL& mesh) noexcept
{
    draw_mesh(mesh, mesh.source && mesh.source->fade);
}


void StrokeRendererGL::draw_mesh(StrokeMeshGL& mesh, const bool should_fade) noexcept
{
    effect.fade.set_value_and_update(should_fade);

    effect.enable();
    mesh.draw();
    effect.disable();
}
