#include <blackboard/app/editor/canvas.hpp>

#include <format>

#include <blackboard/debug/gl_to_string.hpp>
#include <blackboard/debug/logger.hpp>
#include <blackboard/rendering/window_renderer.hpp>




using
bb::debug::GlToString,
bb::debug::Logger,
bb::rendering::WindowRenderer,
bb::editor::Canvas;




Canvas::Canvas() noexcept :
    Component(Vector2{ }),
    Scrollable(*dynamic_cast<MousePositionProvider*>(this)),
    TextureRenderer(0, false, true),

    middle_button(MOUSE_BUTTON_MIDDLE, *this),

    camera(*this, 0.2, 8, 0.13)
{
    clip = false;
    block_input = false;
    layout = ui::LayoutSpec{ .width = ui::LayoutSize::fill(), .height = ui::LayoutSize::fill() };

    camera.bounds_expansion = { 100, 100 };

    clear_color = BLANK;


    add_mouse_button_event(MOUSE_BUTTON_MIDDLE, *this, this);
}




void Canvas::initialize() noexcept
{
    resize_texture_renderer();

    const auto& buffer = frame_buffer();
    const int status = buffer.gl_status();

    Logger::info(std::format("Canvas framebuffer status: {0} ({1:x} = {1})", GlToString::frame_buffer_status(status), status));
    Logger::info(std::format("Requested canvas MSAA sample: {}", buffer.requested_msaa_samples()));
    Logger::info(std::format("Actual canvas MSAA sample: {}", buffer.actual_msaa_samples()));
}





void Canvas::update_self() noexcept
{
    if (IsWindowResized())
        resize_texture_renderer();

    Scrollable::update();

    camera.update();
}


void Canvas::draw_self() noexcept
{
    draw_y_inverted_texture_full();
}




void Canvas::resize_texture_renderer() noexcept
{
    resize(WindowRenderer::screen_resolution());
}
