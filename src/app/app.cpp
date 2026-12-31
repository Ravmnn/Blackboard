#include <blackboard/app/app.hpp>

#include <rlgl.h>

#include <rl_imgui.h>
#include <implot.h>

#include <blackboard/app/paths.hpp>
#include <blackboard/debug/gl_debug.hpp>
#include <blackboard/debug/profiler.hpp>
#include <blackboard/debug/logger.hpp>
#include <blackboard/debug/imgui_style_set.hpp>
#include <blackboard/debug/profiler_imgui.hpp>
#include <blackboard/debug/logger_imgui.hpp>
#include <blackboard/debug/system_info_imgui.hpp>
#include <blackboard/app/debug/inspector_imgui.hpp>
#include <blackboard/app/debug/statistics_imgui.hpp>
#include <blackboard/app/editor/editor.hpp>
#include <blackboard/app/ui/default_ui_style.hpp>
#include <blackboard/app/ui/editor/command_palette.hpp>
#include <blackboard/ui/resource_loader.hpp>




using
std::filesystem::path,

bb::debug::GlDebug,
bb::debug::Profiler,
bb::debug::Logger,
bb::debug::ImGuiStyleSet,
bb::debug::ProfilerImGui,
bb::debug::LoggerImGui,
bb::debug::SystemInfoImGui,
bb::debug::InspectorImGui,
bb::debug::StatisticsImGui,
bb::rendering::WindowRenderer,
bb::ui::Context,
bb::editor::Editor,
bb::App;




// TODO: lazy rendering




void App::initialize() noexcept
{
    SetTraceLogLevel(LOG_WARNING);

    initialize_logger();
    initialize_window();
    initialize_app();
    initialize_imgui();
}


void App::initialize_logger() noexcept
{
    Logger::log_to_stdout = true;
    Logger::log_to_file = true;
    Logger::log_file_directory = Paths::logs();

    Logger::create_log_file();

    Logger::info("Application started");
}


void App::initialize_window() noexcept
{
    const int monitor = GetCurrentMonitor();

    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_WINDOW_MAXIMIZED | FLAG_VSYNC_HINT | FLAG_MSAA_4X_HINT);
    InitWindow(GetMonitorWidth(monitor), GetMonitorHeight(monitor), "Blackboard");
    Window::reset_close_request();
    SetExitKey(KEY_NULL); // Let inner scopes handle Escape before the application exits.
    PollInputEvents();
    SetTargetFPS(0);

    GlDebug::setup_gl_debug();

    Logger::info("Window created", true);
}


void App::initialize_app() noexcept
{
    exit_requested_ = false;

    window_renderer = new WindowRenderer;
    window_renderer->use_buffer_texture = false;

    ui::ResourceLoader::initialize(Paths::resources());
    initialize_font();

    ui_context = new Context;
    ui_context->style = app::DefaultUiStyle::make(&ui_font_);
    initialize_keybindings();

    auto editor_component = std::make_unique<Editor>();
    editor = editor_component.get();
    actions.emplace(*editor);

    ui_context->add_component(std::move(editor_component));
    ui_context->set_focus_to(editor);


    Logger::info("Editor created", true);
}


void App::initialize_keybindings() noexcept
{
    auto& bindings = ui_context->keybindings;
    bindings.bind("blackboard.debug.profiler", { KEY_F1 }, [] { ProfilerImGui::is_open = !ProfilerImGui::is_open; });
    bindings.bind("blackboard.debug.logger", { KEY_F2 }, [] { LoggerImGui::is_open = !LoggerImGui::is_open; });
    bindings.bind("blackboard.debug.system_info", { KEY_F3 }, [] { SystemInfoImGui::is_open = !SystemInfoImGui::is_open; });
    bindings.bind("blackboard.debug.inspector", { KEY_F4 }, [] { InspectorImGui::is_open = !InspectorImGui::is_open; });
    bindings.bind("blackboard.debug.statistics", { KEY_F5 }, [] { StatisticsImGui::is_open = !StatisticsImGui::is_open; });

    bindings.bind("blackboard.debug.ui_wires", { KEY_F6 }, [] { ui_context->show_debug_wires = !ui_context->show_debug_wires; });
    bindings.bind("blackboard.debug.ui_bounds", { .key = KEY_F7 }, [] { ui_context->show_debug_bounds = !ui_context->show_debug_bounds; });
    bindings.bind("blackboard.debug.ui_content", { .key = KEY_F8 }, [] { ui_context->show_debug_content = !ui_context->show_debug_content; });
    bindings.bind("blackboard.debug.ui_margins", { .key = KEY_F9 }, [] { ui_context->show_debug_margins = !ui_context->show_debug_margins; });
    bindings.bind("blackboard.debug.ui_layout", { .key = KEY_F10 }, [] { ui_context->show_debug_layout = !ui_context->show_debug_layout; });
}


void App::initialize_font() noexcept
{
    constexpr auto font_stem = "inter";

    ui_font_.load(font_stem);
    const auto& font_sizes = ui::ResourceLoader::default_variant_sizes;
    const auto variants = ui_font_.variants();

    for (size_t i = 0; i < variants.size(); ++i)
        if (!variants[i].texture.id)
            Logger::warning("Could not load UI font at size " + std::to_string(font_sizes[i]) + ": " + font_stem);
}


void App::initialize_imgui() noexcept
{
    rlImGuiSetup(true);
    ImPlot::CreateContext();

    ImGuiStyleSet::setup_style();

    InspectorImGui::editor = editor;

    Logger::info("ImGui context created", true);
}




void App::deinitialize() noexcept
{
    Logger::info("Application shutting down");

    deinitialize_app();
    deinitialize_imgui();
    deinitialize_window();
    deinitialize_logger();
}


void App::deinitialize_app() noexcept
{
    delete window_renderer;
    actions.reset();
    delete ui_context;

    deinitialize_font();

    window_renderer = nullptr;
    ui_context = nullptr;
    editor = nullptr;

    Logger::info("Editor destroyed", true);
}

void App::deinitialize_font() noexcept
{
    ui_font_.unload();
}


void App::deinitialize_imgui() noexcept
{
    rlImGuiShutdown();
    ImPlot::DestroyContext();

    Logger::info("ImGui context destroyed", true);
}


void App::deinitialize_window() noexcept
{
    CloseWindow();
    Logger::info("Window destroyed", true);
}


void App::deinitialize_logger() noexcept
{
    Logger::info("Bye bye!");

    Logger::close_log_file();
}








void App::update() noexcept
{
    Profiler::begin_root();
    Profiler::begin("app::update");


    rlDisableBackfaceCulling(); // IMGUI enables this every frame, so it also has to be disabled every frame

    ui_context->disable_mouse_input = ImGui::GetIO().WantCaptureMouse;
    ui_context->disable_keyboard_input = ImGui::GetIO().WantCaptureKeyboard;
    ui_context->update();


    Profiler::end();
}




void App::draw() noexcept
{
    window_renderer->begin_render();

    Profiler::begin("app::draw");
    ui_context->draw();
    Profiler::end();

    draw_imgui();


    Profiler::begin("gl::sync");
    window_renderer->end_render();
    Profiler::end();


    Profiler::reset();
    Profiler::end_root();
}


void App::draw_imgui() noexcept
{
    rlImGuiBegin();
    ProfilerImGui::draw(*Profiler::root());
    LoggerImGui::draw();
    SystemInfoImGui::draw();
    InspectorImGui::draw();
    StatisticsImGui::draw(*editor);
    rlImGuiEnd();
}
