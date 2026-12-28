#pragma once

#include <filesystem>
#include <string>
#include <vector>

#include <portable-file-dialogs.h>




namespace bb::ui
{




class Dialog
{
public:
    using Button = pfd::button;
    using Choice = pfd::choice;
    using Icon = pfd::icon;
    using Options = pfd::opt;


    Dialog() = delete;


    // Call on the window thread. These methods wait without updating the editor.
    [[nodiscard]] static std::vector<std::filesystem::path> open_file(const std::string& title,
        const std::filesystem::path& default_path = { },
        const std::vector<std::string>& filters = { "All Files", "*" }, Options options = Options::none);

    [[nodiscard]] static std::filesystem::path save_file(const std::string& title,
        const std::filesystem::path& default_path = { },
        const std::vector<std::string>& filters = { "All Files", "*" }, Options options = Options::none);

    [[nodiscard]] static std::filesystem::path select_folder(const std::string& title,
        const std::filesystem::path& default_path = { }, Options options = Options::none);


    static Button message(const std::string& title, const std::string& text,
        Choice choice = Choice::ok_cancel, Icon icon = Icon::info);

    static void notify(const std::string& title, const std::string& text, Icon icon = Icon::info);


private:
    static void wait_for(pfd::internal::dialog& dialog);
};




}
