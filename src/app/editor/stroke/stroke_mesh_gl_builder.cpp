#include <blackboard/app/editor/stroke/stroke_mesh_gl_builder.hpp>

#include <algorithm>

#include <blackboard/app/editor/stroke/stroke_mesh.hpp>
#include <blackboard/app/editor/stroke/stroke_span.hpp>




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
    if (mesh.empty())
        return mesh_gl;

    mesh_gl->bounds = bounds(mesh);
    if (mesh.geometry == StrokeGeometry::Swept)
    {
        mesh_gl->vertices.reserve(mesh.size() * 6);
        add_swept_vertices(mesh_gl->vertices, mesh.front(), mesh.size() == 1 ? mesh.front() : mesh[1]);
        for (size_t i = 2; i < mesh.size(); ++i)
            add_swept_vertices(mesh_gl->vertices, mesh[i - 1], mesh[i]);
    }
    else
    {
        mesh_gl->vertices.reserve(mesh.size() * 12);
        add_cap_vertices_from_stroke(mesh_gl->vertices, mesh);
        add_vertices_from_stroke(mesh_gl->vertices, mesh);
    }

    if (load_gl_data_automatically && !mesh_gl->vertices.empty())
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




void StrokeMeshGLBuilder::add_swept_vertices(std::vector<StrokeMeshGLVertex>& vertices, const StrokeMeshNode& first, const StrokeMeshNode& second) noexcept
{
    const StrokeSpan span(first, second);
    const float radius = std::max(span.start_radius, span.end_radius);
    if (radius <= 0)
        return;

    const float right = span.length + radius;
    const Vector2 corners[] = { { -radius, -radius }, { right, -radius }, { right, radius }, { -radius, radius } };
    for (const int index : { 0, 1, 2, 0, 2, 3 })
    {
        const Vector2 local = corners[index];
        auto& vertex = vertices.emplace_back(first, span.world_position(local), 0);
        vertex.span_position = local;
        vertex.span_axis = span.axis;
        vertex.span_dimensions = { span.length, span.start_radius, span.end_radius };
        vertex.span_end_color = second.color();
    }
}


Rectangle StrokeMeshGLBuilder::bounds(const StrokeMesh& mesh) noexcept
{
    Vector2 low = mesh.front().position();
    Vector2 high = low;
    for (const auto& node : mesh)
    {
        const Vector2 position = node.position();
        const float radius = node.half_thickness();
        low = { std::min(low.x, position.x - radius), std::min(low.y, position.y - radius) };
        high = { std::max(high.x, position.x + radius), std::max(high.y, position.y + radius) };
    }
    return { low.x, low.y, high.x - low.x, high.y - low.y };
}
