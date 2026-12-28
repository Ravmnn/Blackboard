#pragma once

#include <optional>

#include <blackboard/app/actions.hpp>
#include <blackboard/app/editor/editor.hpp>
#include <blackboard/ui/context.hpp>
#include <blackboard/ui/variable_font.hpp>
#include <blackboard/rendering/window_renderer.hpp>
#include <blackboard/window.hpp>




namespace bb
{




class App
{
private:
    inline static ui::VariableFont ui_font_;
    inline static bool exit_requested_ = false;


public:
    static constexpr std::string Name = "blackboard";


    inline static rendering::WindowRenderer* window_renderer = nullptr;
    inline static ui::Context* ui_context = nullptr;
    inline static editor::Editor* editor = nullptr;
    inline static std::optional<Actions> actions;


    static void initialize() noexcept;
    static void deinitialize() noexcept;

    static void update() noexcept;
    static void draw() noexcept;


    [[nodiscard]] static bool is_open() noexcept { return !exit_requested_ && !Window::should_close(); }
    static void request_exit() noexcept { exit_requested_ = true; }


private:
    static void initialize_logger() noexcept;
    static void initialize_window() noexcept;
    static void initialize_app() noexcept;
    static void initialize_keybindings() noexcept;
    static void initialize_font() noexcept;
    static void initialize_imgui() noexcept;

    static void deinitialize_app() noexcept;
    static void deinitialize_font() noexcept;
    static void deinitialize_imgui() noexcept;
    static void deinitialize_window() noexcept;
    static void deinitialize_logger() noexcept;


    static void draw_imgui() noexcept;
};




}
