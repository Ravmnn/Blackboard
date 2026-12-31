#include <blackboard/rendering/rlgl.hpp>

#include <raymath.h>
#include <rlgl.h>




using bb::rendering::RLGL, bb::rendering::ScopedVisualScale;




void RLGL::draw_render_batch_active() noexcept { rlDrawRenderBatchActive(); }




ScopedVisualScale::ScopedVisualScale(float scale, Vector2 offset) noexcept :
    active_(scale != 1 || offset.x != 0 || offset.y != 0)
{
    if (!active_)
        return;

    rlDrawRenderBatchActive();
    previous_ = rlGetMatrixModelview();
    auto transform = MatrixScale(scale, scale, 1);
    transform.m12 = offset.x;
    transform.m13 = offset.y;
    rlSetMatrixModelview(MatrixMultiply(transform, previous_));
}


ScopedVisualScale::~ScopedVisualScale()
{
    if (!active_)
        return;

    rlDrawRenderBatchActive();
    rlSetMatrixModelview(previous_);
}
