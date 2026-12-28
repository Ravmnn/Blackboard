#include <blackboard/app/ui/editor/command_input.hpp>

#include <blackboard/ui/layout_spec.hpp>




using
bb::ui::LayoutSize,
bb::ui::LayoutSpec,
bb::editor::CommandInput;




CommandInput::CommandInput(const ui::LineTextInputStateStyle& style) noexcept
    : ui::LineTextInputFrame("Type in command...",
        ui::Style::override(style, [](ui::LineTextInputStyle& state)
        {
            state.background.radius = 50;
            state.text.font_size = 22;
        }))
{
    layout = LayoutSpec::centered();
    layout->width = LayoutSize::percent(0.4);
    layout->height = LayoutSize::fixed(40);

    content.padding = ui::Insets::symmetric(0, 16);
}
