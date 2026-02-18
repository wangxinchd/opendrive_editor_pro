#pragma once

#include "map_base/open_drive_map.h"

#include <string>
#include <memory>

#include <pugixml.hpp>

namespace map_base {

/**
 * @brief XODR文件读取器
 *
 * 负责解析OpenDRIVE格式的XODR文件，转换为map_base数据模型
 */
class XodrReader {
public:
    XodrReader() = default;

    /**
     * @brief 从文件读取XODR
     * @param file_path 文件路径
     * @return 解析后的地图指针
     */
    std::unique_ptr<OpenDriveMap> read(const std::string& file_path);

    /**
     * @brief 从字符串读取XODR
     * @param content XODR内容
     * @return 解析后的地图指针
     */
    std::unique_ptr<OpenDriveMap> read_from_string(const std::string& content);

    /**
     * @brief 获取错误信息
     */
    const std::string& error_message() const { return error_message_; }

    /**
     * @brief 是否有错误
     */
    bool has_error() const { return !error_message_.empty(); }

private:
    /**
     * @brief 解析OpenDRIVE根节点
     */
    bool parse_open_drive(const pugi::xml_node& node, OpenDriveMap& map);

    /**
     * @brief 解析header节点
     */
    bool parse_header(const pugi::xml_node& node, OpenDriveMap& map);

    /**
     * @brief 解析road节点
     */
    bool parse_road(const pugi::xml_node& node, OpenDriveMap& map);

    /**
     * @brief 解析planView节点
     */
    bool parse_plan_view(const pugi::xml_node& node, Road& road);

    /**
     * @brief 解析geometry节点
     */
    bool parse_geometry(const pugi::xml_node& node, PlanView& plan_view);

    /**
     * @brief 解析lanes节点
     */
    bool parse_lanes(const pugi::xml_node& node, Road& road);

    /**
     * @brief 解析laneSection节点
     */
    bool parse_lane_section(const pugi::xml_node& node, Road& road);

    /**
     * @brief 解析lane节点
     */
    LanePtr parse_lane(const pugi::xml_node& node);

    /**
     * @brief 解析width节点
     */
    LaneWidthPtr parse_width(const pugi::xml_node& node);

    /**
     * @brief 解析道路链接
     */
    void parse_road_link(const pugi::xml_node& node, Road& road);

    std::string error_message_;
};

}  // namespace map_base
