###############################################################################
# map_base - 地图数据模型库
###############################################################################

cmake_minimum_required(VERSION 3.16)

# 源文件
set(MAP_BASE_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/geometry/point2d.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/geometry/pose2d.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/geometry/line.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/geometry/arc.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/geometry/spiral.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/geometry/param_poly3.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/geometry/plan_view.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/lane/lane.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/lane/lane_section.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/lane/road.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/open_drive_map.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/junction.cpp
)

# 创建库
add_library(map_base STATIC ${MAP_BASE_SOURCES})
target_link_libraries(map_base PUBLIC Eigen3::Eigen pugixml)
target_include_directories(map_base PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# 安装
install(TARGETS map_base
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/ DESTINATION include
    FILES_MATCHING PATTERN "*.h")

