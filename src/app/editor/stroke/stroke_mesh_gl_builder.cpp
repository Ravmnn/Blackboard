#include <blackboard/app/editor/stroke/stroke_mesh_gl_builder.hpp>

#include <blackboard/app/editor/stroke/stroke_mesh.hpp>




using
bb::editor::StrokeMeshGL,
bb::editor::StrokeMeshGLBuilder;




std::unique_ptr<StrokeMeshGL> StrokeMeshGLBuilder::build(std::unique_ptr<StrokeMesh>& mesh) noexcept
{
    auto mesh_gl = build(*mesh);
    mesh_gl->source = std::move(mesh);

    return mesh_gl;
}


std::unique_ptr<StrokeMeshGL> StrokeMeshGLBuilder::build(const StrokeMesh& mesh) noexcept
{
    std::unique_ptr<StrokeMeshGL> mesh_gl = std::make_unique<StrokeMeshGL>();
    mesh_gl->vertices.reserve(mesh.size() * 12);

    if (!mesh.size())
        return mesh_gl;

    add_cap_vertices_from_stroke(mesh_gl->vertices, mesh);
    add_vertices_from_stroke(mesh_gl->vertices, mesh);

    if (load_gl_data_automatically)
        mesh_gl->load_gl_data();

    return mesh_gl;
}


void StrokeMeshGLBuilder::add_vertices_from_stroke(std::vector<StrokeMeshGLVertex>& vertices, const StrokeMesh& mesh) noexcept
{
    for (size_t i = 0; i < mesh.size() - 1; i++)
        add_vertices_from_stroke_node(vertices, mesh[i], mesh[i + 1]);
}


void StrokeMeshGLBuilder::add_cap_vertices_from_stroke(std::vector<StrokeMeshGLVertex>& vertices, const StrokeMesh& mesh) const noexcept
{
    if (mesh.size() == 1)
    {
        add_circle_vertices_from_stroke_node(vertices, mesh.front());
        return;
    }

    add_end_cap_vertices(vertices, mesh.front(), true);

    for (size_t i = 1; i + 1 < mesh.size(); i++)
        if (mesh[i].curvature() >= cap_curvature)
            add_circle_vertices_from_stroke_node(vertices, mesh[i]);

    add_end_cap_vertices(vertices, mesh.back(), false);
}


void StrokeMeshGLBuilder::add_vertices_from_stroke_node(std::vector<StrokeMeshGLVertex>& vertices, const StrokeMeshNode& current, const StrokeMeshNode& next) noexcept
{
    // current top triangle
    vertices.emplace_back(current, current.position(), 1);
    vertices.emplace_back(current, current.edge.top, 0);
    vertices.emplace_back(next, next.position(), 1);

    // next top triangle
    vertices.emplace_back(next, next.position(), 1);
    vertices.emplace_back(next, next.edge.top, 0);
    vertices.emplace_back(current, current.edge.top, 0);

    // current bottom triangle
    vertices.emplace_back(current, current.position(), 1);
    vertices.emplace_back(current, current.edge.bottom, 0);
    vertices.emplace_back(next, next.position(), 1);

    // next bottom triangle
    vertices.emplace_back(next, next.position(), 1);
    vertices.emplace_back(current, current.edge.bottom, 0);
    vertices.emplace_back(next, next.edge.bottom, 0);
}


void StrokeMeshGLBuilder::add_circle_vertices_from_stroke_node(std::vector<StrokeMeshGLVertex>& vertices, const StrokeMeshNode& node) noexcept
{
    const std::vector<SectionTriangle> triangles = Draw::calculate_circle_section_triangles(node.position(), node.half_thickness(), 50);

    for (const auto& triangle : triangles)
        add_triangle_vertices(vertices, node, triangle);
}


void StrokeMeshGLBuilder::add_end_cap_vertices(std::vector<StrokeMeshGLVertex>& vertices, const StrokeMeshNode& node, const bool is_start) noexcept
{
    constexpr uint32_t CapResolution = 50;

    for (size_t i = 0; i < CapResolution; i++)
        add_triangle_vertices(vertices, node, node.end_cap_triangle(is_start, i, CapResolution));
}


void StrokeMeshGLBuilder::add_triangle_vertices(std::vector<StrokeMeshGLVertex>& vertices, const StrokeMeshNode& node, const SectionTriangle& triangle) noexcept
{
    vertices.emplace_back(node, triangle.center, 1);
    vertices.emplace_back(node, triangle.current, 0);
    vertices.emplace_back(node, triangle.next, 0);
}
