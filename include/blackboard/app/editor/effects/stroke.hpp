#pragma once

#include <blackboard/rendering/effects/effect.hpp>




namespace bb::editor
{




class StrokeEffect : public rendering::Effect
{
public:
    rendering::EffectProperty<Matrix> mvp;
    rendering::EffectProperty<float> camera_zoom;
    rendering::EffectProperty<float> smoothness;
    rendering::EffectProperty<float> smoothness_min;
    rendering::EffectProperty<float> smoothness_max;
    rendering::EffectProperty<float> smoothness_thickness_influence;
    rendering::EffectProperty<int> fade;
    rendering::EffectProperty<int> write_coverage;
    rendering::EffectProperty<float> selection_border;


    StrokeEffect() noexcept;


    void update() noexcept override;
};




}
