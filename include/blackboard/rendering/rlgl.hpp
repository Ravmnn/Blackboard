#pragma once

#include <raylib.h>




namespace bb::rendering
{




class RLGL
{
public:
    static void draw_render_batch_active() noexcept;
};




// Transform the batch, not its vertices: SDF shaders need the original vertex coordinates.
class ScopedVisualScale
{
private:
    bool active_;
    Matrix previous_;


public:
    ScopedVisualScale(float scale, Vector2 offset) noexcept;
    ~ScopedVisualScale();

    ScopedVisualScale(const ScopedVisualScale&) = delete;
    ScopedVisualScale& operator=(const ScopedVisualScale&) = delete;
};




}
