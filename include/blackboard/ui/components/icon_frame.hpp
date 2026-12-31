#pragma once

#include <blackboard/ui/components/frame.hpp>
#include <blackboard/ui/components/icon.hpp>




namespace bb::ui
{




class IconFrame : public Frame<Icon>
{
public:
    explicit IconFrame(const std::filesystem::path& stem, const IconStyle& style = { }, const RoundedRectangleStyle& frame_style = { });
    IconFrame(Vector2 position, Vector2 size, const std::filesystem::path& stem,
        const IconStyle& style = { }, const RoundedRectangleStyle& frame_style = { });

    explicit IconFrame(Texture texture, const IconStyle& style = { }, const RoundedRectangleStyle& frame_style = { }) noexcept;
    IconFrame(Vector2 position, Vector2 size, Texture texture,
        const IconStyle& style = { }, const RoundedRectangleStyle& frame_style = { }) noexcept;
};




}
