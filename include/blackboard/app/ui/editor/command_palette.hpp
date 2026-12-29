#pragma once

#include <blackboard/app/ui/editor/command_input.hpp>
#include <blackboard/app/ui/editor/command_list.hpp>
#include <blackboard/ui/components/layout.hpp>
#include <blackboard/ui/components/popup.hpp>




namespace bb::editor
{




class CommandPalette : public ui::Popup<ui::Layout>
{
private:
    static constexpr Vector2 HiddenInputPosition{ 0, -100 };
    static constexpr Vector2 HiddenListPosition{ 0, 0 };
    static constexpr Vector2 HiddenFullscreenButtonPosition{ 0, -150 };
    static constexpr Vector2 ShownInputPosition{ 0, 10 };
    static constexpr Vector2 ShownListPosition{ 0, 20 };
    static constexpr Vector2 ShownFullscreenButtonPosition{ 0, 10 };

    Component& focus_to_restore_;


public:
    Layout* top_layout = nullptr;

    CommandInput* input = nullptr;
    ui::ToggleButton* fullscreen = nullptr;

    CommandList* list = nullptr;


    explicit CommandPalette(Component& focus_to_restore) noexcept;


protected:
    void initialize() noexcept override;

    void on_show() noexcept override;
    void on_hide() noexcept override;

    Component* focus_after_hide() noexcept override { return &focus_to_restore_; }


private:
    void register_default_commands() const noexcept;
};




}
