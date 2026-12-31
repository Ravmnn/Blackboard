#pragma once

#include <blackboard/app/editor/tools/tool.hpp>
#include <blackboard/app/editor/tools/brush/body.hpp>
#include <blackboard/app/editor/tools/brush/stroke_input.hpp>




namespace bb::editor
{




class Brush : public Tool
{
private:
    BrushStrokeInput input_;


protected:
    Color color_;


public:
    float thickness;
    BrushStrokeSettings stroke_settings; // Snapshotted when the next gesture begins.

    BrushBody body;


    friend class BrushBody;


    Brush(EditorEnvironment& environment, float thickness) noexcept;


    void update() noexcept override;
    void draw() noexcept override;


    [[nodiscard]] Vector2 position() const noexcept override;
    [[nodiscard]] Rectangle bounding_box() const noexcept override { return body.bounding_box(); }
    [[nodiscard]] const Color& color() const noexcept { return color_; }

    [[nodiscard]] const Stroke& stroke() const noexcept { return input_.stroke(); }
    [[nodiscard]] uint64_t stroke_revision() const noexcept { return input_.revision(); }
    void clear_stroke() noexcept { input_.clear(); }


private:
    void update_when_active() noexcept override;
    void sample_pointer() noexcept;
    void finish_stroke() noexcept;
    [[nodiscard]] float current_thickness() const noexcept;


protected:
    void on_got_active() noexcept override;
    void on_got_inactive() noexcept override;
    void on_changed_out() noexcept override;
};




}
