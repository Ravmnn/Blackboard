project('Blackboard', 'cpp',
    default_options: ['warning_level=3', 'cpp_std=c++23']
)

add_project_arguments(
    '-Wno-missing-field-initializers',
    language: 'cpp'
)


cc = meson.get_compiler('cpp')




math_lib = cc.find_library('m', required: true)

project_dep = declare_dependency(include_directories: include_directories('include'))

raylib_dep = subproject('raylib').get_variable('raylib_dep')
imgui_dep = subproject('imgui').get_variable('imgui_dep')
platform_folders_dep = subproject('platform_folders').get_variable('platform_folders_dep')
hwinfo_dep = subproject('hwinfo').get_variable('hwinfo_dep')
portable_file_dialogs_dep = subproject('portable_file_dialogs').get_variable('portable_file_dialogs_dep')

global_deps = [
    math_lib, project_dep, raylib_dep, imgui_dep, platform_folders_dep, hwinfo_dep,
    portable_file_dialogs_dep
]




subdir('src')