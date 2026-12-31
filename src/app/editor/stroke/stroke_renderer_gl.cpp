#include <blackboard/app/editor/stroke/stroke_renderer_gl.hpp>

#include <cmath>

#include <algorithm>

#include <rlgl.h>

#include <blackboard/camera_matrix.hpp>
#include <blackboard/window.hpp>
#include <blackboard/app/editor/effects/selection.hpp>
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


void StrokeRendererGL::set_camera(const Camera2D& camera) noexcept
{
    camera_ = camera;
    effect.mvp = CameraMatrix::get_orthographic_matrix_from_camera(camera);
    effect.camera_zoom = camera.zoom;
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


void StrokeRendererGL::draw_stroke_mesh_gl(StrokeMeshGL& mesh, SelectionEffect* const selection) noexcept
{
    if (mesh.vertices.empty() || (!selection && view_area && !CheckCollisionRecs(*view_area, mesh.bounds)))
        return;

    constexpr float SelectionBorder = 3; // Screen pixels outside the stroke, independent of zoom.
    const Rectangle region = screen_bounds(mesh.bounds, selection ? SelectionBorder : 0);
    if (region.width <= 0 || region.height <= 0)
        return;

    // Clear, resolve and compose only where this stroke can contribute.
    rlDrawRenderBatchActive();
    const bool restore_scissor = glIsEnabled(GL_SCISSOR_TEST);
    GLint previous_scissor[4];
    if (restore_scissor)
        glGetIntegerv(GL_SCISSOR_BOX, previous_scissor);

    glEnable(GL_SCISSOR_TEST);
    glScissor((int)region.x, (int)(composition_.resolution().y - region.y - region.height), (int)region.width, (int)region.height);

    const bool should_fade = mesh.source && mesh.source->fade;
    if (selection)
    {
        effect.selection_border.set_value_and_update(SelectionBorder);
        draw_stroke_layer(mesh);
        compose_stroke_layer(should_fade, selection);
        effect.selection_border.set_value_and_update(0);
    }

    draw_stroke_layer(mesh);
    compose_stroke_layer(should_fade, nullptr);

    if (restore_scissor)
        glScissor(previous_scissor[0], previous_scissor[1], previous_scissor[2], previous_scissor[3]);
    else
        glDisable(GL_SCISSOR_TEST);
}


Rectangle StrokeRendererGL::screen_bounds(const Rectangle& bounds, const float selection_border) const noexcept
{
    const Vector2 resolution = composition_.resolution();
    if (!camera_)
        return { 0, 0, resolution.x, resolution.y };

    const Vector2 corners[] = {
        { bounds.x, bounds.y },
        { bounds.x + bounds.width, bounds.y },
        { bounds.x, bounds.y + bounds.height },
        { bounds.x + bounds.width, bounds.y + bounds.height }
    };
    Vector2 low = GetWorldToScreen2D(corners[0], *camera_);
    Vector2 high = low;
    for (const auto& corner : corners)
    {
        const Vector2 point = GetWorldToScreen2D(corner, *camera_);
        low = { std::min(low.x, point.x), std::min(low.y, point.y) };
        high = { std::max(high.x, point.x), std::max(high.y, point.y) };
    }

    if (!std::isfinite(low.x) || !std::isfinite(low.y) || !std::isfinite(high.x) || !std::isfinite(high.y))
        return { 0, 0, resolution.x, resolution.y };

    const float padding = 2 + selection_border; // Include subpixel coverage beyond the silhouette.
    low = { std::clamp(std::floor(low.x - padding), 0.0f, resolution.x),
        std::clamp(std::floor(low.y - padding), 0.0f, resolution.y) };
    high = { std::clamp(std::ceil(high.x + padding), 0.0f, resolution.x),
        std::clamp(std::ceil(high.y + padding), 0.0f, resolution.y) };
    return { low.x, low.y, high.x - low.x, high.y - low.y };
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


void StrokeRendererGL::compose_stroke_layer(const bool should_fade, SelectionEffect* const selection) noexcept
{
    constexpr Color EraserPreviewTint = { 170, 170, 170, 170 }; // Scale premultiplied RGB and alpha together.
    const Texture texture = stroke_layer_->contents().texture;

    BeginBlendMode(BLEND_ALPHA_PREMULTIPLY);
    composition_.begin_render();
    if (selection)
    {
        selection->compose_stroke.set_value_and_update(true);
        selection->enable();
    }

    DrawTextureRec(texture, { 0, 0, (float)texture.width, (float)-texture.height }, {}, should_fade ? EraserPreviewTint : WHITE);

    if (selection)
    {
        selection->disable();
        selection->compose_stroke.set_value_and_update(false);
    }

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
