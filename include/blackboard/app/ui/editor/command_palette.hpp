#pragma once

#include <blackboard/ui/components/layout_frame.hpp>
#include <blackboard/ui/components/line_text_input_frame.hpp>
#include <blackboard/ui/components/popup.hpp>




namespace bb::editor
{




class CommandInput : public ui::LineTextInputFrame
{
private:
    static constexpr Vector2 Size{ 420, 40 };

    [[nodiscard]] static ui::LineTextInputStateStyle pill_style(ui::LineTextInputStateStyle style) noexcept;


public:
    explicit CommandInput(const ui::LineTextInputStateStyle& style = {}) noexcept;
};




class CommandList : public ui::LayoutFrame
{
public:
    explicit CommandList(const ui::RoundedRectangleStyle& style = {}) noexcept;
};




class CommandPalette : public ui::Popup<ui::Layout>
{
private:
    static constexpr Vector2 HiddenInputPosition{ 0, -100 };
    static constexpr Vector2 ShownInputPosition{ 0, 10 };
    static constexpr Vector2 HiddenListPosition{ 0, 0 };
    static constexpr Vector2 ShownListPosition{ 0, 20 };

    Component& focus_to_restore_;


public:
    CommandInput* input = nullptr;
    CommandList* list = nullptr;


    explicit CommandPalette(Component& focus_to_restore) noexcept;


protected:
    void initialize() noexcept override;

    void on_show() noexcept override;
    void on_hide() noexcept override;

    Component* focus_after_hide() noexcept override { return &focus_to_restore_; }
};




}
