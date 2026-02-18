###############################################################################
# editor - 编辑器核心库
###############################################################################

cmake_minimum_required(VERSION 3.16)

# 源文件
set(EDITOR_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/edit_operation.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/map_editor.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/validation_engine.cpp
)

# 创建库
add_library(editor STATIC ${EDITOR_SOURCES})
target_link_libraries(editor PUBLIC map_base map_io)
target_include_directories(editor PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/src/map_base
)

# 安装
install(TARGETS editor
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)

