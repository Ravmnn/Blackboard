#include <blackboard/rendering/frame_buffer.hpp>

#include <rlgl.h>

#include <blackboard/rendering/window_renderer.hpp>




using
bb::rendering::FrameBuffer,
bb::rendering::WindowRenderer;




FrameBuffer::FrameBuffer(const uint16_t msaa_samples, const bool use_depth, const bool use_stencil) noexcept
    : FrameBuffer(WindowRenderer::screen_resolution(), msaa_samples, use_depth, use_stencil)
{}


FrameBuffer::FrameBuffer(const Vector2& size, const uint16_t msaa_samples, const bool use_depth, const bool use_stencil) noexcept
    : FrameBuffer((uint32_t)size.x, (uint32_t)size.y, msaa_samples, use_depth, use_stencil)
{}


FrameBuffer::FrameBuffer(const uint32_t width, const uint32_t height, const uint16_t msaa_samples, const bool use_depth, const bool use_stencil) noexcept
{
    width_ = width;
    height_ = height;
    requested_msaa_samples_ = msaa_samples;

    initialize_actual_msaa_samples(use_depth, use_stencil);
    load(use_depth, use_stencil);
}


void FrameBuffer::initialize_actual_msaa_samples(const bool use_depth, const bool use_stencil) noexcept
{
    if (use_depth && use_stencil)
        actual_msaa_samples_ = pick_samples(requested_msaa_samples_, { GL_RGBA8, GL_DEPTH24_STENCIL8 });
    else if (use_depth)
        actual_msaa_samples_ = pick_samples(requested_msaa_samples_, { GL_RGBA8, GL_DEPTH_COMPONENT24 });
    else if (use_stencil)
        actual_msaa_samples_ = pick_samples(requested_msaa_samples_, { GL_RGBA8, GL_STENCIL_INDEX8 });
    else
        actual_msaa_samples_ = pick_samples(requested_msaa_samples_, { GL_RGBA8 });
}


void FrameBuffer::load(const bool load_depth, const bool load_stencil) noexcept
{
    load_resolve_frame_buffer();
    load_frame_buffer();

    load_render_buffer(color_render_buffer_, GL_RGBA8, GL_COLOR_ATTACHMENT0);
    load_depth_and_stencil_buffers(load_depth, load_stencil);

    enable_frame_buffer();
    frame_buffer_gl_status_ = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    disable_frame_buffer();
}


void FrameBuffer::load_depth_and_stencil_buffers(const bool load_depth, const bool load_stencil) noexcept
{
    // Having both stencil and depth buffers in separated render buffers is unsupported by some drivers,
    // so make sure that there is a special handler in case we wanna create the two that uses the compact
    // version GL_DEPTH24_STENCIL8

    if (load_depth && load_stencil)
    {
        load_render_buffer(depth_render_buffer_, GL_DEPTH24_STENCIL8, GL_DEPTH_STENCIL_ATTACHMENT);
        stencil_render_buffer_ = depth_render_buffer_;
        return;
    }

    if (load_depth)
        load_render_buffer(depth_render_buffer_, GL_DEPTH_COMPONENT24, GL_DEPTH_ATTACHMENT);

    if (load_stencil)
        load_render_buffer(stencil_render_buffer_, GL_STENCIL_INDEX8, GL_STENCIL_ATTACHMENT);
}


void FrameBuffer::unload() noexcept
{
    glDeleteRenderbuffers(1, &color_render_buffer_);

    if (has_depth_buffer())
        glDeleteRenderbuffers(1, &depth_render_buffer_);

    if (has_stencil_buffer() && stencil_render_buffer_ != depth_render_buffer_)
        glDeleteRenderbuffers(1, &stencil_render_buffer_);

    glDeleteFramebuffers(1, &frame_buffer_);
    rlUnloadFramebuffer(resolve_frame_buffer_);
    rlUnloadTexture(resolve_texture_.id);
}




void FrameBuffer::load_resolve_frame_buffer() noexcept
{
    resolve_frame_buffer_ = rlLoadFramebuffer();
    rlEnableFramebuffer(resolve_frame_buffer_);

    load_resolve_texture();
}


void FrameBuffer::load_resolve_texture() noexcept
{
    Texture2D texture = {};
    texture.id = rlLoadTexture(nullptr, (int)width_, (int)height_, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8, 1);
    texture.width = (int)width_;
    texture.height = (int)height_;
    texture.mipmaps = 1;
    texture.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;

    rlFramebufferAttach(resolve_frame_buffer_, texture.id, RL_ATTACHMENT_COLOR_CHANNEL0, RL_ATTACHMENT_TEXTURE2D, 0);

    resolve_texture_ = texture;
}



void FrameBuffer::load_frame_buffer() noexcept
{
    glGenFramebuffers(1, &frame_buffer_);
}


void FrameBuffer::load_render_buffer(uint32_t& buffer_id, const uint32_t format, const uint32_t attachment)
{
    enable_frame_buffer();

    glGenRenderbuffers(1, &buffer_id);
    glBindRenderbuffer(GL_RENDERBUFFER, buffer_id);
    glRenderbufferStorageMultisample(GL_RENDERBUFFER, actual_msaa_samples_, format, (int)width(), (int)height());
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, attachment, GL_RENDERBUFFER, buffer_id);

    disable_frame_buffer();
}




void FrameBuffer::enable() noexcept
{
    rlDrawRenderBatchActive();

    enable_frame_buffer();
    glViewport(0, 0, (int)width(), (int)height());
    set_texture_projection_matrix();
}


void FrameBuffer::disable() noexcept
{
    rlDrawRenderBatchActive();

    copy_frame_buffer_to_resolve_texture();
    disable_frame_buffer();

    glViewport(0, 0, GetScreenWidth(), GetScreenHeight());
    set_window_projection_matrix();
}


void FrameBuffer::copy_frame_buffer_to_resolve_texture() const noexcept
{
    glBindFramebuffer(GL_READ_FRAMEBUFFER, frame_buffer_);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, resolve_frame_buffer_);
    glBlitFramebuffer(0, 0, (int)width(), (int)height(),
                       0, 0, (int)width(), (int)height(),
                       GL_COLOR_BUFFER_BIT, GL_LINEAR);
}


void FrameBuffer::set_texture_projection_matrix() const noexcept
{
    rlMatrixMode(RL_PROJECTION);
    rlLoadIdentity();
    rlOrtho(0, (double)width(), (double)height(), 0, 0.0, 1.0);

    rlMatrixMode(RL_MODELVIEW);
    rlLoadIdentity();
}


void FrameBuffer::set_window_projection_matrix() const noexcept
{
    rlMatrixMode(RL_PROJECTION);
    rlLoadIdentity();
    rlOrtho(0, GetScreenWidth(), GetScreenHeight(), 0, 0.0, 1.0);
    rlMatrixMode(RL_MODELVIEW);
    rlLoadIdentity();
}




RenderTexture FrameBuffer::to_render_texture() const noexcept
{
    RenderTexture texture;

    texture.id = resolve_frame_buffer_;
    texture.texture = resolve_texture_;

    texture.depth.id = depth_render_buffer_;
    texture.depth.width = (int)width_;
    texture.depth.height = (int)height_;
    texture.depth.format = 0;
    texture.depth.mipmaps = 1;

    return texture;
}




uint32_t FrameBuffer::pick_samples(const uint32_t requested, const std::initializer_list<GLenum>& formats) noexcept
{
    if (requested == 0)
        return 0;

    for (GLint candidate : supported_samples(*formats.begin()))
    {
        if ((uint32_t)candidate > requested)
            continue;

        bool in_all = true;
        for (GLenum f : formats)
        {
            auto v = supported_samples(f);
            in_all &= std::find(v.begin(), v.end(), candidate) != v.end();
        }

        if (in_all)
            return (uint32_t)candidate;
    }

    return 0;
}


std::vector<int> FrameBuffer::supported_samples(const uint32_t format) noexcept
{
    int count = 0;
    glGetInternalformativ(GL_RENDERBUFFER, format, GL_NUM_SAMPLE_COUNTS, 1, &count);

    std::vector<int> samples(count);

    if (count > 0)
        glGetInternalformativ(GL_RENDERBUFFER, format, GL_SAMPLES, count, samples.data());

    return samples; // descrescent order
}
