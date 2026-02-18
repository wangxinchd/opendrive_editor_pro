###############################################################################
# map_io - 地图 I/O 库
###############################################################################

cmake_minimum_required(VERSION 3.16)

# 源文件
set(MAP_IO_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/xodr_reader.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/xodr_writer.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/xodr_validator.cpp
)

# 创建库
add_library(map_io STATIC ${MAP_IO_SOURCES})
target_link_libraries(map_io PUBLIC map_base pugixml)
target_include_directories(map_io PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/src/map_base
)

# 安装
install(TARGETS map_io
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)

# 测试
if(BUILD_TESTS)
    add_subdirectory(tests)
endif()

