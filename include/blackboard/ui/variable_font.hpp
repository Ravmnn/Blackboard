#pragma once

#include <filesystem>
#include <span>
#include <vector>

#include <raylib.h>

#include <blackboard/ui/font_loader.hpp>




namespace bb::ui
{




class VariableFont
{
private:
    std::vector<Font> variants_;


public:
    VariableFont() = default;
    ~VariableFont();

    VariableFont(const VariableFont&) = delete;
    VariableFont& operator=(const VariableFont&) = delete;


    // Load and release textures while the graphics context is active.
    void load(const std::filesystem::path& path, std::span<const int> sizes = FontLoader::default_variant_sizes);
    void unload() noexcept;


    [[nodiscard]] std::span<const Font> variants() const noexcept { return variants_; }
    [[nodiscard]] Font font_for_size(float size) const noexcept;
};




}
