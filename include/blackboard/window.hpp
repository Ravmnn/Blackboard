#pragma once

#include <raylib.h>
#include <raymath.h>




namespace bb
{



class Window
{
private:
    inline static Vector2 last_size_ = {};
    inline static Vector2 last_position_ = {};
    inline static bool close_requested_ = false;


public:
    static void reset_close_request() noexcept { close_requested_ = false; }
    static bool should_close() noexcept { return close_requested_ || WindowShouldClose(); }


    static void poll_events() noexcept
    {
        // raylib resets the native close flag on each poll; keep it until the main loop can exit.
        close_requested_ |= WindowShouldClose();
        PollInputEvents();
        close_requested_ |= WindowShouldClose();
    }


    static void refresh() noexcept
    {
        last_size_ = size();
        last_position_ = position();
    }


    static Vector2 position() noexcept { return GetWindowPosition(); }
    static Vector2 size() noexcept { return { (float)GetScreenWidth(), (float)GetScreenHeight() }; }


    static bool resized() noexcept
    {
        const bool has = last_size_ != size();
        refresh();

        return has;
    }

    static bool moved() noexcept
    {
        const bool has = last_position_ != position();
        refresh();

        return has;
    }
};




}
