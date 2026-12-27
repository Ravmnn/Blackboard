#include <blackboard/app/ui/editor/command_entry.hpp>

#include <cctype>

#include <algorithm>
#include <utility>

#include <blackboard/ui/context.hpp>




using bb::editor::CommandEntry;




CommandEntry::CommandEntry(std::string name, Action action, const ui::ButtonStateStyle& style) noexcept :
    Button({}, {}, style),
    name_(std::move(name)),
    action_(std::move(action))
{
    layout = ui::LayoutSpec{ .width = ui::LayoutSize::fill(), .height = ui::LayoutSize::fixed(36) };
    padding = ui::Insets::symmetric(0, 12);
}


void CommandEntry::initialize() noexcept
{
    auto label = context->factory.create_text(Vector2{}, name_);
    label->layout = ui::LayoutSpec::aligned(ui::Alignment::Start, ui::Alignment::Center);
    label->layout->width = ui::LayoutSize::fill();
    label->overflow = ui::TextOverflow::EllipseEnd;
    add_child(std::move(label));
}




bool CommandEntry::matches(std::string_view query) const noexcept
{
    const auto same_letter = [](unsigned char first, unsigned char second) { return std::tolower(first) == std::tolower(second); };
    return query.empty() || !std::ranges::search(name_, query, same_letter).empty();
}


void CommandEntry::execute() noexcept
{
    if (accepts_interaction() && action_)
        action_();
}
