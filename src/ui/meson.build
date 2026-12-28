subdir('components')




sources = files(
    'clickable.cpp', 'focusable.cpp', 'keybindings.cpp', 'scrollable.cpp', 'context.cpp', 'context_component_factory.cpp',
    'resource_loader.cpp', 'variable_font.cpp', 'dialog.cpp'
)

ui_lib = static_library('ui', sources,
    dependencies: global_deps,
    link_with: components_lib
)
