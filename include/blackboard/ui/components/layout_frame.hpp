#pragma once

#include <blackboard/ui/components/frame.hpp>
#include <blackboard/ui/components/layout.hpp>




namespace bb::ui
{




class LayoutFrame : public Frame<Layout>
{
public:
    LayoutFrame(Layout::Direction direction, Vector2 position, Vector2 size, Layout::Metrics metrics, const RoundedRectangleStyle& style = {}) noexcept;
    explicit LayoutFrame(Layout::Direction direction, Layout::Metrics metrics = {}, const RoundedRectangleStyle& style = {}) noexcept;
};




}
