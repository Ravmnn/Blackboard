#pragma once

#include <cstdint>
#include <optional>
#include <span>
#include <vector>

#include <blackboard/app/editor/stroke/stroke.hpp>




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
    friend class DocumentFile;

private:
    std::vector<DocumentStroke> strokes_;
    StrokeId next_stroke_id_ = 1;


public:
    [[nodiscard]] const std::vector<DocumentStroke>& strokes() const noexcept { return strokes_; }
    [[nodiscard]] const DocumentStroke* find_stroke(StrokeId id) const noexcept;
    [[nodiscard]] DocumentStroke* find_stroke(StrokeId id) noexcept;


    const DocumentStroke& add_stroke(Stroke stroke);
    [[nodiscard]] std::optional<DocumentStroke> extract_stroke(StrokeId id);
    const DocumentStroke& restore_stroke(DocumentStroke entry);


    // IDs must be sorted and unique. Restore only entries previously extracted.
    [[nodiscard]] std::vector<DocumentStroke> extract_strokes(std::span<const StrokeId> ids);
    void restore_strokes(std::vector<DocumentStroke> entries);


    [[nodiscard]] std::vector<DocumentStroke> extract_all_strokes() noexcept;
};




}
