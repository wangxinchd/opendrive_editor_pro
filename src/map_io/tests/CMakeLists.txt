# Tests for map_io module

# xodr_reader 测试可执行文件
add_executable(test_xodr_reader
    test_xodr_reader.cpp
)

target_link_libraries(test_xodr_reader PRIVATE
    map_base
    map_io
)

