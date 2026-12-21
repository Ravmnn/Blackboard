#pragma once

#include <cstddef>
#include <cstdint>
#include <span>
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
    struct Edit
    {
        std::vector<StrokeId> ids;
        std::vector<DocumentStroke> removed; // An edit owns the strokes only while they are absent from the document.
    };


    std::vector<DocumentStroke> strokes_;
    StrokeId next_stroke_id_ = 1;

    std::vector<Edit> history_;
    std::size_t history_position_ = 0;


public:
    [[nodiscard]] const std::vector<DocumentStroke>& strokes() const noexcept { return strokes_; }
    [[nodiscard]] const DocumentStroke* find_stroke(StrokeId id) const noexcept;


    const DocumentStroke& add_stroke(const Stroke& stroke);
    void remove_stroke(StrokeId id) noexcept;
    void remove_strokes(std::span<const StrokeId> ids);


    // The returned IDs are valid until the next document edit.
    [[nodiscard]] std::span<const StrokeId> undo();
    [[nodiscard]] std::span<const StrokeId> redo();


private:
    void reserve_history_entry();
    void record_edit(Edit edit) noexcept;
    void toggle_edit(Edit& edit);
};




}
