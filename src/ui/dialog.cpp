#include <blackboard/ui/dialog.hpp>

#include <raylib.h>

#include <blackboard/window.hpp>




using bb::ui::Dialog;




std::vector<std::filesystem::path> Dialog::open_file(const std::string& title,
    const std::filesystem::path& default_path, const std::vector<std::string>& filters, Options options)
{
    pfd::open_file dialog(title, default_path.string(), filters, options);
    wait_for(dialog);
    const auto files = dialog.result();
    return { files.begin(), files.end() };
}


std::filesystem::path Dialog::save_file(const std::string& title,
    const std::filesystem::path& default_path, const std::vector<std::string>& filters, Options options)
{
    pfd::save_file dialog(title, default_path.string(), filters, options);
    wait_for(dialog);
    return dialog.result();
}


std::filesystem::path Dialog::select_folder(const std::string& title,
    const std::filesystem::path& default_path, Options options)
{
    pfd::select_folder dialog(title, default_path.string(), options);
    wait_for(dialog);
    return dialog.result();
}




Dialog::Button Dialog::message(const std::string& title, const std::string& text, Choice choice, Icon icon)
{
    pfd::message dialog(title, text, choice, icon);
    wait_for(dialog);
    return dialog.result();
}


void Dialog::notify(const std::string& title, const std::string& text, Icon icon)
{
    pfd::notify dialog(title, text, icon);
    wait_for(dialog);
}




void Dialog::wait_for(pfd::internal::dialog& dialog)
{
    constexpr int PollIntervalMs = 16;

    // Otherwise raylib can wait for a window event indefinitely while minimized.
    const bool window_ready = IsWindowReady();
    const bool restore_minimized_wait = window_ready && !IsWindowState(FLAG_WINDOW_ALWAYS_RUN);
    if (restore_minimized_wait)
        SetWindowState(FLAG_WINDOW_ALWAYS_RUN);

    while (!dialog.ready(PollIntervalMs))
        if (window_ready)
            Window::poll_events();

    if (restore_minimized_wait)
        ClearWindowState(FLAG_WINDOW_ALWAYS_RUN);
}
