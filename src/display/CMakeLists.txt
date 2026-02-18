###############################################################################
# display - Qt 显示/UI 库
###############################################################################

cmake_minimum_required(VERSION 3.16)

# 源文件
set(DISPLAY_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/main_window/main_window.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/widgets/road_tree_widget.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/widgets/map_view.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/widgets/property_panel.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/widgets/map_graphics_view.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/dialogs/road_editor_dialog.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/dialogs/lane_editor_dialog.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/dialogs/settings_dialog.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/settings/map_settings.cpp
)

# UI文件
set(UI_FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/main_window/main_window.ui
    ${CMAKE_CURRENT_SOURCE_DIR}/dialogs/road_editor_dialog.ui
    ${CMAKE_CURRENT_SOURCE_DIR}/dialogs/lane_editor_dialog.ui
    ${CMAKE_CURRENT_SOURCE_DIR}/dialogs/settings_dialog.ui
)

# 编译UI文件
qt5_wrap_ui(UI_HEADERS ${UI_FILES})

# 创建库
add_library(display STATIC ${DISPLAY_SOURCES} ${UI_HEADERS})
target_link_libraries(display PUBLIC editor Qt5::Widgets)
target_include_directories(display PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/src/map_base
    ${CMAKE_SOURCE_DIR}/src/editor
    ${CMAKE_BINARY_DIR}/src/display
)

# 安装
install(TARGETS display
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/ DESTINATION include
    FILES_MATCHING PATTERN "*.h" PATTERN "*.ui")
