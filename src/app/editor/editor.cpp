#include <blackboard/app/editor/editor.hpp>

#include <memory>

#include <rlgl.h>

#include <blackboard/camera_matrix.hpp>
#include <blackboard/debug/profiler.hpp>
#include <blackboard/ui/context.hpp>
#include <blackboard/app/editor/actions/new_stroke.hpp>
#include <blackboard/app/editor/actions/remove_stroke.hpp>
#include <blackboard/app/editor/actions/remove_strokes.hpp>
#include <blackboard/app/editor/actions/stroke_set_color.hpp>
#include <blackboard/app/editor/stroke/stroke_cleaner.hpp>
#include <blackboard/app/editor/stroke/stroke_mesh_collider.hpp>
#include <blackboard/app/ui/editor/color_menu.hpp>
#include <blackboard/app/ui/editor/command_palette.hpp>




using
bb::math::Segment,
bb::debug::Profiler,
bb::rendering::TextureRenderer,
bb::ui::Component,
bb::editor::StrokeMesh,
bb::editor::StrokeMeshNode,
bb::editor::StrokeMeshCollider,
bb::editor::Editor;




Editor::Editor() noexcept : Editor(std::make_unique<Canvas>())
{
}


Editor::Editor(std::unique_ptr<Canvas> canvas) noexcept :
    Component(Vector2{}),
    Clickable(static_cast<const MousePositionProvider&>(*canvas)),
    canvas_(canvas.get()),
    background_(*this, 2, 0.5),

    mouse_late_mode_indicator_(*canvas_, *this),

    stroke_mesh_generator(3),

    palette(DefaultPaletteColor),
    draw_environment(*this),
    selection_environment(*this)
{
    clip = false;
    layout = ui::LayoutSpec{ .width = ui::LayoutSize::fill(), .height = ui::LayoutSize::fill() };

    stroke_renderer.effect.smoothness = 0.2;
    stroke_renderer.effect.smoothness_thickness_influence = 25;


    set_current_environment(draw_environment);

    environment_changed.subscribe([this]() noexcept { on_environment_changed(); }, "blackboard.editor.environment_changed_callback");
    tool_changed.subscribe([this]() noexcept { on_tool_changed(); }, "blackboard.editor.tool_changed_callback");


    add_child(std::move(canvas));
}


void Editor::initialize() noexcept
{
    initialize_keybindings();
    initialize_color_menu();
    initialize_command_palette();
}


void Editor::initialize_keybindings() noexcept
{
    // TODO: add a way of capturing only not registered keybindings and use them to summon actions

    // TODO: move below to actions (after supporting keybinding for actions)
    keybindings.bind("blackboard.editor.command_palette.toggle", { KEY_ESCAPE }, [this] { command_palette->toggle(); });
    keybindings.bind("blackboard.editor.undo", { .key = KEY_Z, .ctrl = true }, [this] { undo(); });
    keybindings.bind("blackboard.editor.redo", { .key = KEY_Z, .ctrl = true, .shift = true }, [this] { redo(); });
    keybindings.bind("blackboard.editor.redo_alternate", { .key = KEY_Y, .ctrl = true }, [this] { redo(); });

    keybindings.bind("blackboard.debug.points", { KEY_ONE }, [this] { stroke_debug_renderer.draw_points = !stroke_debug_renderer.draw_points; });
    keybindings.bind("blackboard.debug.samples", { KEY_TWO }, [this] { stroke_debug_renderer.draw_samples = !stroke_debug_renderer.draw_samples; });
    keybindings.bind("blackboard.debug.edges", { KEY_THREE }, [this] { stroke_debug_renderer.draw_edges = !stroke_debug_renderer.draw_edges; });
    keybindings.bind("blackboard.debug.wire_mode", { KEY_FOUR }, [this] { wire_mode = !wire_mode; });
}


void Editor::initialize_color_menu() noexcept
{
    auto menu = context->factory.create_radial_layout<ColorMenu>(*this);
    color_menu = menu.get();
    add_child(std::move(menu));

    color_menu->add_colors({
        DefaultPaletteColor,
        { 255, 255, 255, 255 }, { 0, 0, 0, 255 }, { 50, 50, 50, 255 },
        { 128, 128, 128, 255 }, { 200, 200, 200, 255 }, { 220, 38, 38, 255 },
        { 153, 27, 27, 255 }, { 248, 113, 113, 255 }, { 236, 72, 153, 255 },
        { 251, 182, 206, 255 }, { 217, 70, 239, 255 }, { 124, 58, 237, 255 },
        { 76, 29, 149, 255 }, { 67, 56, 202, 255 }, { 37, 99, 235, 255 },
        { 59, 130, 246, 255 }, { 14, 165, 233, 255 }, { 6, 182, 212, 255 },
        { 20, 184, 166, 255 }, { 22, 163, 74, 255 }, { 74, 222, 128, 255 },
        { 132, 204, 22, 255 }, { 163, 230, 53, 255 }, { 234, 179, 8, 255 },
        { 253, 224, 71, 255 }, { 234, 88, 12, 255 }, { 251, 146, 60, 255 },
        { 120, 53, 15, 255 }, { 161, 98, 7, 255 }, { 214, 188, 150, 255 }
    });

    color_menu->color_selected.subscribe([this](const Color& color) { palette.set_current_color(color); }, "editor.color_selected_callback");
}


void Editor::initialize_command_palette() noexcept
{
    auto panel = context->factory.create_layout<CommandPalette>(*this);
    command_palette = panel.get();
    add_child(std::move(panel));
}




void Editor::update() noexcept
{
    Profiler::begin("editor::update");


    Clickable::update();

    update_focus();
    update_background();
    Component::update();

    background_.update();
    current_environment_->update();
    mouse_late_mode_indicator_.update();

    update_tool_changed_event();
    update_vanish_animations();
    update_effects();

    stroke_renderer.view_area = canvas_->camera.bounding_box();
    stroke_renderer.update();

    Profiler::end();
}


bool Editor::has_input_focus() const noexcept
{
    return is_focused() && context && context->has_input_focus(*this);
}


void Editor::update_focus() noexcept
{
    if (is_pressed() && caught_mouse_input)
        context->set_focus_to(this);
}


void Editor::on_pointer_cancelled() noexcept
{
    if (captures_button(MOUSE_BUTTON_LEFT) && current_environment_->current_tool()->active())
        current_environment_->current_tool()->disable();
}


void Editor::update_background() noexcept
{
    if (dynamic_background_color)
        background_.effect.background_color = palette.background_color_from_current();
    else
        background_.effect.background_color = DefaultBackgroundColor;
}


void Editor::update_tool_changed_event() noexcept
{
    if (current_environment_->current_tool() != last_tool_)
        tool_changed.trigger();

    last_tool_ = current_environment_->current_tool();
}


void Editor::update_vanish_animations() noexcept
{
    std::erase_if(vanish_animations_, [](const auto& vanish) noexcept { return vanish->is_transparent(); });

    for (auto& vanish : vanish_animations_)
        if (vanish)
            vanish->update();
}


void Editor::update_effects() noexcept
{
    stroke_renderer.effect.mvp = CameraMatrix::get_orthographic_matrix_from_camera(canvas_->raylib_camera()   );
    stroke_renderer.effect.camera_zoom = canvas_->raylib_camera().zoom;

    stroke_renderer.effect.update();
}




void Editor::draw_self() noexcept
{
    Profiler::begin("editor::draw");


    draw_background();
    draw_strokes();
    stroke_renderer.draw_composition();

    draw_to_canvas();


    Profiler::end();
}


void Editor::draw_to_canvas() noexcept
{
    Profiler::begin("editor::draw::canvas");


    canvas_->begin_render();
        canvas_->camera.enable();
            draw_debug_strokes();

            current_environment_->draw();
            mouse_late_mode_indicator_.draw();

            draw_vanish_animations();
        canvas_->camera.disable();
    canvas_->end_render();


    Profiler::end();
}


void Editor::draw_background() noexcept
{
    canvas_->camera.enable();
    background_.draw();
    canvas_->camera.disable();
}


void Editor::draw_strokes() noexcept
{
    Profiler::begin("editor::draw::strokes");


    stroke_renderer.wire_mode = wire_mode;
    stroke_renderer.clear_composition();
    draw_cached_and_brush_strokes();


    Profiler::end();
}


void Editor::draw_cached_and_brush_strokes() noexcept
{
    for (const auto& entry : document_.strokes())
        if (!entry.stroke.points.empty())
            stroke_renderer.draw_stroke_mesh_gl(*stroke_meshes_.at(entry.id));

    if (!draw_environment.brush.draw_finished())
        if (auto brush_stroke = brush_stroke_mesh())
            stroke_renderer.draw_stroke_mesh(*brush_stroke);
}


void Editor::draw_debug_strokes() noexcept
{
    if (!stroke_debug_renderer.any_draw_enabled())
        return;

    for (const auto& entry : document_.strokes())
        if (!entry.stroke.points.empty())
            stroke_debug_renderer.draw(stroke_mesh(entry.id));

    const auto brush_mesh = stroke_mesh_generator.generate_mesh(draw_environment.brush.stroke());

    if (brush_mesh)
        stroke_debug_renderer.draw(*brush_mesh);
}


void Editor::draw_vanish_animations() noexcept
{
    for (auto& vanish : vanish_animations_)
        if (vanish)
            vanish->draw();
}




std::unique_ptr<StrokeMesh> Editor::brush_stroke_mesh() const noexcept
 {
    const Stroke clean_stroke = StrokeCleaner().clean(draw_environment.brush.stroke());
    return stroke_mesh_generator.generate_mesh(clean_stroke);
}




void Editor::set_current_environment(EditorEnvironment& environment) noexcept
{
    if (current_environment_)
        current_environment_->disable();

    current_environment_ = &environment;
    current_environment_->enable();

    environment_changed.trigger();
}




StrokeMesh* Editor::get_stroke_under_point(const Vector2& point) noexcept
{
    for (const auto& entry : document_.strokes())
    {
        if (entry.stroke.points.empty())
            continue;

        auto& mesh = stroke_mesh(entry.id);
        if (StrokeMeshCollider::stroke_contains_point(mesh, point))
            return &mesh;
    }

    return nullptr;
}


StrokeMesh* Editor::get_stroke_intersecting_segment(const Segment& segment) noexcept
{
    for (const auto& entry : document_.strokes())
    {
        if (entry.stroke.points.empty())
            continue;

        auto& mesh = stroke_mesh(entry.id);
        if (!mesh.fade && StrokeMeshCollider::stroke_intersects_with_segment(mesh, segment))
            return &mesh;
    }

    return nullptr;
}


StrokeMeshNode* Editor::get_stroke_mesh_node_under_point(const Vector2& point) noexcept
{
    for (const auto& entry : document_.strokes())
    {
        if (entry.stroke.points.empty())
            continue;

        if (auto* node = StrokeMeshCollider::get_stroke_mesh_node_colliding_with_point(stroke_mesh(entry.id), point); node)
            return node;
    }

    return nullptr;
}


StrokeMesh& Editor::stroke_mesh(const StrokeId id) noexcept
{
    return *stroke_meshes_[id]->source;
}


void Editor::add_stroke(const Stroke& stroke) noexcept
{
    if (stroke.points.empty())
        return;

    history_.execute(std::make_unique<NewStroke>(*this, stroke));
}


void Editor::remove_stroke(const StrokeMesh& mesh) noexcept
{
    const auto* target = &mesh;
    remove_strokes({ &target, 1 });
}


void Editor::remove_strokes(const std::span<const StrokeMesh* const> meshes) noexcept
{
    if (meshes.empty())
        return;

    std::vector<StrokeId> ids;
    ids.reserve(meshes.size());
    for (const auto& [id, cached_mesh] : stroke_meshes_)
        if (std::ranges::contains(meshes, cached_mesh->source.get()))
            ids.push_back(id);

    if (ids.size() == 1)
        history_.execute(std::make_unique<RemoveStroke>(*this, ids.front()));
    else if (!ids.empty())
        history_.execute(std::make_unique<RemoveStrokes>(*this, std::move(ids)));
}


void Editor::set_stroke_color(const StrokeId id, const Color color) noexcept
{
    history_.execute(std::make_unique<StrokeSetColor>(*this, id, color));
}




void Editor::undo() noexcept
{
    history_.undo();
}


void Editor::redo() noexcept
{
    history_.redo();
}




void Editor::cache_stroke_mesh(const DocumentStroke& entry) noexcept
{
    if (entry.stroke.points.empty())
        return;

    const Stroke clean_stroke = StrokeCleaner().clean(entry.stroke);
    stroke_meshes_.emplace(entry.id, stroke_mesh_generator.generate_mesh_gl(clean_stroke));
}


void Editor::discard_stroke_mesh(const StrokeId id) noexcept
{
    const auto cached_mesh = stroke_meshes_.find(id);
    if (cached_mesh == stroke_meshes_.end())
        return;

    const auto& mesh = *cached_mesh->second->source;
    selection_environment.forget_stroke(mesh);
    draw_environment.eraser.forget_stroke(mesh);
    stroke_meshes_.erase(cached_mesh);
}








void Editor::on_environment_changed() noexcept
{

}


void Editor::on_tool_changed() noexcept
{
    if (!last_tool_)
        return;

    constexpr float ScaleSpeed = 2.5;
    constexpr float TransparencySpeed = 1.75;

    auto vanish = std::make_unique<Vanish<Tool>>(*last_tool_, ScaleSpeed, TransparencySpeed);
    vanish_animations_.push_back(std::move(vanish));
}
