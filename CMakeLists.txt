cmake_minimum_required(VERSION 3.16)
project(opendrive_editor VERSION 0.1.0 LANGUAGES CXX)

# 设置构建类型（Debug 或 Release）
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug" CACHE STRING "Build type" FORCE)
endif()
set(CMAKE_BUILD_TYPE ${CMAKE_BUILD_TYPE} CACHE STRING "Build type" FORCE)

# 打印构建类型信息
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ Compiler: ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Debug 模式额外选项
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    set(CMAKE_CXX_FLAGS_DEBUG "-g -O0 -Wall -Wextra")
else()
    set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Qt自动处理MOC
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

# 选项
option(BUILD_TESTS "Build tests" ON)
option(BUILD_SHARED_LIBS "Build shared libraries" OFF)

# 查找Qt5
find_package(Qt5 REQUIRED COMPONENTS Core Widgets)

# 查找Eigen3
find_package(Eigen3 REQUIRED)

# 添加pugixml
add_subdirectory(third_party/pugixml)

# 头文件目录
include_directories(
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/map_base
    ${CMAKE_SOURCE_DIR}/src/map_io
    ${CMAKE_SOURCE_DIR}/third_party/pugixml
    ${CMAKE_BINARY_DIR}/src/display
    ${Qt5_INCLUDE_DIRS}
)

# ========== 构建模块 (源代码与CMakeLists.txt放在一起) ==========

# 1. map_base - 地图数据模型库
add_subdirectory(src/map_base)

# 2. map_io - 地图I/O库
add_subdirectory(src/map_io)

# 3. editor - 编辑器核心库
add_subdirectory(src/editor)

# 4. display - Qt显示/UI库
add_subdirectory(src/display)

# ========== 可执行文件 ==========

# 主测试可执行文件
add_executable(opendrive_map_test
    src/map_test.cpp
)
target_link_libraries(opendrive_map_test PRIVATE
    map_base
    map_io
    editor
    Qt5::Core
    Qt5::Widgets
)

# UI测试可执行文件
add_executable(opendrive_editor_ui
    src/ui_main.cpp
)
target_link_libraries(opendrive_editor_ui PRIVATE
    map_base
    map_io
    editor
    display
    Qt5::Core
    Qt5::Widgets
)

# ========== 安装 ==========

install(TARGETS opendrive_map_test opendrive_editor_ui
    RUNTIME DESTINATION bin
)

install(DIRECTORY src/display/ DESTINATION share/opendrive_editor/ui
    FILES_MATCHING PATTERN "*.ui")

# 测试
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(test)
endif()
