#pragma once

#include <string_view>

#include <blackboard/ui/components/button.hpp>




namespace bb
{
    struct Action;

    namespace ui
    {
        class Layout;
    }
}


namespace bb::editor
{




class CommandEntry : public ui::Button
{
private:
    const Action& action_;
    std::function<void()> custom_execute_ = nullptr;

    bool selected_ = false;
    bool details_visible_ = false;

    ui::Text* name_text_ = nullptr;

    ui::Layout* details_layout_ = nullptr;
    ui::Text* type_text_ = nullptr;
    ui::Text* origin_text_ = nullptr;


public:
    CommandEntry(const Action& action, std::function<void()> custom_execute, const ui::ButtonStateStyle& button_style) noexcept;


    [[nodiscard]] bool matches(std::string_view query) const noexcept;
    [[nodiscard]] bool is_selected() const noexcept { return selected_; }
    void set_selected(bool selected) noexcept { selected_ = selected; }
    void execute() noexcept;


    void show_details() noexcept { set_details_visible(true); }
    void hide_details() noexcept { set_details_visible(false); }


protected:
    void initialize() noexcept override;

    void update_self() noexcept override;

    void on_press(const MouseButtonEvent& /*unused*/) noexcept override {} // Keep keyboard focus in the input.
    void on_click(const MouseButtonEvent& /*unused*/) noexcept override { execute(); }


private:
    void set_details_visible(bool show) noexcept;
};




}
