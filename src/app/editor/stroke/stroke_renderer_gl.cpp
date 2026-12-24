#include <blackboard/app/editor/stroke/stroke_renderer_gl.hpp>

#include <rlgl.h>

#include <blackboard/window.hpp>
#include <blackboard/app/editor/stroke/stroke_mesh_gl_builder.hpp>




using bb::editor::StrokeRendererGL;




StrokeRendererGL::StrokeRendererGL() noexcept
{
    composition_.clear_on_enable = false;
}




void StrokeRendererGL::update() noexcept
{
    if (!Window::resized())
        return;

    composition_.resize(Window::size());

    if (stroke_layer_)
        stroke_layer_->resize(composition_.resolution());
}




void StrokeRendererGL::draw_composition() const noexcept
{
    BeginBlendMode(BLEND_ALPHA_PREMULTIPLY);
    composition_.draw_y_inverted_texture_full();
    EndBlendMode();
}


void StrokeRendererGL::clear_composition() noexcept
{
    composition_.clear();
}




void StrokeRendererGL::draw_stroke_mesh(const StrokeMesh& mesh) noexcept
{
    draw_stroke_mesh_gl(*StrokeMeshGLBuilder().build(mesh));
}


void StrokeRendererGL::draw_stroke_mesh_gl(StrokeMeshGL& mesh) noexcept
{
    draw_stroke_layer(mesh);
    compose_stroke_layer(mesh.source && mesh.source->fade);
}




void StrokeRendererGL::draw_stroke_layer(StrokeMeshGL& mesh) noexcept
{
    if (!stroke_layer_)
        stroke_layer_ = std::make_unique<rendering::TextureRenderer>(composition_.resolution(), 0, true);

    stroke_layer_->begin_render();

    // Depth stores inverse alpha, so the most covered fragment also supplies the color.
    rlEnableDepthTest();
    rlDisableColorBlend();
    if (wire_mode)
        rlEnableWireMode();

    draw_mesh(mesh, false, true);

    if (wire_mode)
        rlDisableWireMode();
    rlEnableColorBlend();
    rlDisableDepthTest();
    stroke_layer_->end_render();
}


void StrokeRendererGL::compose_stroke_layer(const bool should_fade) noexcept
{
    constexpr Color EraserPreviewTint = { 170, 170, 170, 170 }; // Scale premultiplied RGB and alpha together.
    const Texture texture = stroke_layer_->contents().texture;

    BeginBlendMode(BLEND_ALPHA_PREMULTIPLY);
    composition_.begin_render();
    DrawTextureRec(texture, { 0, 0, (float)texture.width, (float)-texture.height }, {}, should_fade ? EraserPreviewTint : WHITE);
    composition_.end_render();
    EndBlendMode();
}




void StrokeRendererGL::draw_stroke_mesh_gl_immediate(StrokeMeshGL& mesh) noexcept
{
    draw_mesh(mesh, mesh.source && mesh.source->fade, false);
}


void StrokeRendererGL::draw_mesh(StrokeMeshGL& mesh, const bool should_fade, const bool write_coverage) noexcept
{
    effect.fade.set_value_and_update(should_fade);
    effect.write_coverage.set_value_and_update(write_coverage);

    effect.enable();
    mesh.draw();
    effect.disable();
}
