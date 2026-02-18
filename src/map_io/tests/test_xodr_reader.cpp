/**
 * @brief XodrReader 测试程序
 *
 * 用于测试 xodr_reader 功能，读取 xodr 文件并导出地图信息
 */

#include "map_io/xodr_reader.h"
#include "map_base/open_drive_map.h"

#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Usage: " << argv[0] << " <xodr_file> [output_dir]" << std::endl;
        std::cout << "  xodr_file: 输入的 xodr 文件路径" << std::endl;
        std::cout << "  output_dir: 输出目录 (default: ./)" << std::endl;
        return 1;
    }

    std::string xodr_file = argv[1];
    std::string output_dir = (argc >= 3) ? argv[2] : "./";

    std::cout << "Reading xodr file: " << xodr_file << std::endl;

    map_base::XodrReader reader;
    auto map = reader.read(xodr_file);

    if (!map) {
        std::cerr << "Error: Failed to read xodr file: " << reader.error_message() << std::endl;
        return 1;
    }

    std::cout << "Successfully read map!" << std::endl;
    std::cout << "  Map name: " << map->name() << std::endl;
    std::cout << "  Version: " << map->version() << std::endl;
    std::cout << "  Number of roads: " << map->num_roads() << std::endl;

    // 调用 dump 函数导出地图信息
    std::cout << "\nDumping map to: " << output_dir << std::endl;
    map->dump(output_dir);

    std::cout << "Dump completed!" << std::endl;

    return 0;
}

