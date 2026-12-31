#pragma once

#include <filesystem>
#include <unordered_map>

#include <blackboard/ui/focusable.hpp>
#include <blackboard/ui/clickable.hpp>
#include <blackboard/ui/components/component.hpp>
#include <blackboard/app/editor/mouse_late_mode_indicator.hpp>
#include <blackboard/app/editor/vanish.hpp>
#include <blackboard/app/editor/palette.hpp>
#include <blackboard/app/editor/canvas.hpp>
#include <blackboard/app/editor/document.hpp>
#include <blackboard/app/editor/document_file.hpp>
#include <blackboard/app/editor/actions/action_history.hpp>
#include <blackboard/app/editor/stroke/stroke_mesh_debug_renderer.hpp>
#include <blackboard/app/editor/stroke/stroke_mesh_generator.hpp>
#include <blackboard/app/editor/stroke/stroke_mesh_gl.hpp>
#include <blackboard/app/editor/stroke/stroke_renderer_gl.hpp>
#include <blackboard/app/editor/editor_background.hpp>
#include <blackboard/app/editor/editor_drawing_environment.hpp>
#include <blackboard/app/editor/editor_selection_environment.hpp>




namespace bb::editor
{




class ColorMenu;
class CommandPalette;


class Editor final : public ui::Component, public ui::Clickable, public ui::Focusable
{
private:
    static constexpr Color DefaultPaletteColor = { 211, 211, 211, 255 };
    static constexpr Color DefaultBackgroundColor = { 18, 18, 18, 255 };


    Canvas* canvas_ = nullptr;
    EditorBackground background_;

    MouseLateModeIndicator mouse_late_mode_indicator_;

    std::vector<std::unique_ptr<Vanish<Tool>>> vanish_animations_;

    EditorEnvironment* current_environment_ = nullptr;
    Tool* last_tool_ = nullptr;

public:
    ColorMenu* color_menu = nullptr;
    CommandPalette* command_palette = nullptr;


    StrokeMeshDebugRenderer stroke_debug_renderer;
    StrokeRendererGL stroke_renderer;
    StrokeMeshGenerator stroke_mesh_generator;


private:
    friend class NewStroke;
    friend class RemoveStroke;
    friend class RemoveStrokes;
    friend class StrokeSetColor;


    Document document_;
    std::optional<std::filesystem::path> document_file_;

    ActionHistory history_;

    std::unordered_map<StrokeId, std::unique_ptr<StrokeMeshGL>> stroke_meshes_; // One derived mesh per non-empty stroke; drawing order comes from the document.
    std::unique_ptr<StrokeMeshGL> brush_preview_;
    uint64_t brush_preview_revision_ = 0;


public:
    Palette palette; // The drawing environment's brush reads the palette during construction.
    EditorDrawingEnvironment draw_environment;
    EditorSelectionEnvironment selection_environment;


    bool dynamic_background_color = false;

    bool wire_mode = false;


    Event<> environment_changed;
    Event<> tool_changed;


    Editor() noexcept;


    void update() noexcept override;


    [[nodiscard]] Canvas& canvas() noexcept { return *canvas_; }
    [[nodiscard]] const Canvas& canvas() const noexcept { return *canvas_; }
    [[nodiscard]] bool has_input_focus() const noexcept;
    [[nodiscard]] const Document& document() const noexcept { return document_; }
    [[nodiscard]] size_t document_triangle_count() const noexcept;
    [[nodiscard]] size_t preview_triangle_count() const noexcept;
    [[nodiscard]] const EditorEnvironment& current_environment() const noexcept { return *current_environment_; }

    [[nodiscard]] bool is_point_over(const Vector2& /* unused */) const noexcept override { return true; }

    void set_current_environment(EditorEnvironment& environment) noexcept;


    StrokeMesh* get_stroke_under_point(const Vector2& point) noexcept;
    StrokeMesh* get_stroke_intersecting_segment(const math::Segment& segment) noexcept;
    StrokeMesh* get_stroke_under_mouse() noexcept;

    StrokeMeshNode* get_stroke_mesh_node_under_point(const Vector2& point) noexcept;

    [[nodiscard]] StrokeMesh& stroke_mesh(StrokeId id) noexcept; // The ID must belong to a non-empty stroke in document().


    void add_stroke(const Stroke& stroke) noexcept;
    void remove_stroke(const StrokeMesh& mesh) noexcept;
    void remove_strokes(std::span<const StrokeMesh* const> meshes) noexcept;
    void clear_canvas() noexcept;
    void set_stroke_color(StrokeId id, Color color) noexcept;


    void save_document();
    void save_document_as();
    void open_document();
    void new_document() noexcept;
    [[nodiscard]] bool has_document_changed() const noexcept;


    void undo() noexcept;
    void redo() noexcept;


private:
    explicit Editor(std::unique_ptr<Canvas> canvas) noexcept;

    void initialize() noexcept override;
    void initialize_color_menu() noexcept;
    void initialize_command_palette() noexcept;


    bool on_unhandled_keybinding(ui::KeyChord chord, bool repeated) override;
    void on_pointer_cancelled() noexcept override;


    void update_focus() noexcept;
    void update_background() noexcept;
    void update_tool_changed_event() noexcept;
    void update_vanish_animations() noexcept;
    void update_effects() noexcept;


    void save_document_to(std::filesystem::path path);
    void replace_document(Document document, std::optional<std::filesystem::path> path) noexcept;
    static void show_document_file_error(const char* title, const std::filesystem::path& path, DocumentFile::Error error);


    void cache_stroke_mesh(const DocumentStroke& entry) noexcept;
    void discard_stroke_mesh(StrokeId id) noexcept;


    void draw_self() noexcept override;
    void draw_to_canvas() noexcept;

    void draw_background() noexcept;
    void draw_strokes() noexcept;
    void draw_cached_and_brush_strokes() noexcept;
    void draw_debug_strokes() noexcept;

    void draw_vanish_animations() noexcept;


    void update_brush_preview() noexcept;


    void on_environment_changed() noexcept;
    void on_tool_changed() noexcept;
};




}
