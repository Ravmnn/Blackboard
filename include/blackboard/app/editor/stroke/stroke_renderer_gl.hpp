#pragma once

#include <optional>

#include <blackboard/rendering/texture_renderer.hpp>
#include <blackboard/app/editor/effects/stroke.hpp>
#include <blackboard/app/editor/stroke/stroke_renderer.hpp>




namespace bb::editor
{




class StrokeMeshGL;
class SelectionEffect;


class StrokeRendererGL : public StrokeRenderer, public Updateable
{
private:
    rendering::TextureRenderer composition_;
    std::unique_ptr<rendering::TextureRenderer> stroke_layer_;
    std::optional<Camera2D> camera_;


public:
    StrokeEffect effect;
    bool wire_mode = false;


    StrokeRendererGL() noexcept;


    void update() noexcept override;
    void set_camera(const Camera2D& camera) noexcept;


    void draw_composition() const noexcept;
    void clear_composition() noexcept;


    void draw_stroke_mesh(const StrokeMesh& mesh) noexcept override;
    void draw_stroke_mesh_gl(StrokeMeshGL& mesh, SelectionEffect* selection = nullptr) noexcept;
    void draw_stroke_mesh_gl_immediate(StrokeMeshGL& mesh) noexcept;


private:
    [[nodiscard]] Rectangle screen_bounds(const Rectangle& bounds, float selection_border) const noexcept;
    void draw_stroke_layer(StrokeMeshGL& mesh) noexcept;
    void compose_stroke_layer(bool should_fade, SelectionEffect* selection) noexcept;
    void draw_mesh(StrokeMeshGL& mesh, bool should_fade, bool write_coverage) noexcept;
};




}
