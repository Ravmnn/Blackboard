#pragma once

#include <cstdint>
#include <vector>

#include <blackboard/editor/stroke/stroke.hpp>




namespace bb::editor
{




using StrokeId = std::uint64_t;


struct DocumentStroke
{
    StrokeId id;
    Stroke stroke;
};


class Document
{
private:
    std::vector<DocumentStroke> strokes_;
    StrokeId next_stroke_id_ = 1;


public:
    [[nodiscard]] const std::vector<DocumentStroke>& strokes() const noexcept { return strokes_; }


    const DocumentStroke& add_stroke(const Stroke& stroke);
    void remove_stroke(StrokeId id) noexcept;
};




}
