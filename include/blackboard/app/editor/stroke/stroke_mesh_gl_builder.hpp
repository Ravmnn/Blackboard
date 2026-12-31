#pragma once

#include <blackboard/draw.hpp>
#include <blackboard/app/editor/stroke/stroke_mesh_gl.hpp>




namespace bb::editor
{




class StrokeMeshGLBuilder
{
public:
    float cap_curvature = 0.5;
    bool load_gl_data_automatically = true;


    std::unique_ptr<StrokeMeshGL> build(std::unique_ptr<StrokeMesh>& mesh) noexcept;
    std::unique_ptr<StrokeMeshGL> build(const StrokeMesh& mesh) noexcept;


private:
    static void add_vertices_from_stroke(std::vector<StrokeMeshGLVertex>& vertices, const StrokeMesh& mesh) noexcept;
    void add_cap_vertices_from_stroke(std::vector<StrokeMeshGLVertex>& vertices, const StrokeMesh& mesh) const noexcept;

    static void add_vertices_from_stroke_node(std::vector<StrokeMeshGLVertex>& vertices, const StrokeMeshNode& current, const StrokeMeshNode& next) noexcept;
    static void add_circle_vertices_from_stroke_node(std::vector<StrokeMeshGLVertex>& vertices, const StrokeMeshNode& node) noexcept;
    static void add_end_cap_vertices(std::vector<StrokeMeshGLVertex>& vertices, const StrokeMeshNode& node, bool is_start) noexcept;

    static void add_triangle_vertices(std::vector<StrokeMeshGLVertex>& vertices, const StrokeMeshNode& node, const SectionTriangle& triangle) noexcept;
    static void add_swept_vertices(std::vector<StrokeMeshGLVertex>& vertices, const StrokeMeshNode& first, const StrokeMeshNode& second) noexcept;
    [[nodiscard]] static Rectangle bounds(const StrokeMesh& mesh) noexcept;

};




}
