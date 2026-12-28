#pragma once

#include <cstdlib>

#include <filesystem>

#include <platform_folders.h>

#include <blackboard/app/app.hpp>




namespace bb
{




class AppPaths
{
public:
    static std::filesystem::path fonts() noexcept { return resources() / "fonts"; }

    static std::filesystem::path resources() noexcept
    {
        const char* app_dir = std::getenv("APPDIR");

        if (app_dir == nullptr || app_dir[0] == '\0')
            return "./resources"; // Path of resources folder when in a development environment.

        return std::filesystem::path(app_dir) / "usr/share" / App::Name;
    }

    static std::filesystem::path data() noexcept { return std::filesystem::path(sago::getDataHome()) / App::Name; }
    static std::filesystem::path logs() noexcept { return data() / "logs"; }
};




}
