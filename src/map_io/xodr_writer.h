#pragma once

#include "map_base/open_drive_map.h"

#include <string>
#include <memory>

#include <pugixml.hpp>

namespace map_base {

/**
 * @brief XODR文件写入器
 *
 * 负责将map_base数据模型序列化为OpenDRIVE格式的XODR文件
 */
class XodrWriter {
public:
    XodrWriter() = default;

    /**
     * @brief 将地图写入文件
     * @param map 地图指针
     * @param file_path 文件路径
     * @return 是否成功
     */
    bool write(const OpenDriveMap& map, const std::string& file_path);

    /**
     * @brief 将地图写入字符串
     * @param map 地图指针
     * @return XODR格式的字符串
     */
    std::string write_to_string(const OpenDriveMap& map);

    /**
     * @brief 获取错误信息
     */
    const std::string& error_message() const { return error_message_; }

    /**
     * @brief 是否有错误
     */
    bool has_error() const { return !error_message_.empty(); }

    /**
     * @brief 设置缩进字符串（默认4个空格）
     */
    void set_indent(const std::string& indent) { indent_ = indent; }

private:
    /**
     * @brief 写入XML声明
     */
    void write_xml_declaration(pugi::xml_node node);

    /**
     * @brief 写入header节点
     */
    void write_header(pugi::xml_node parent, const OpenDriveMap& map);

    /**
     * @brief 写入road节点
     */
    void write_road(pugi::xml_node parent, const Road& road);

    /**
     * @brief 写入planView节点
     */
    void write_plan_view(pugi::xml_node parent, const Road& road);

    /**
     * @brief 写入geometry节点
     */
    void write_geometry(pugi::xml_node parent, const Geometry& geometry);

    /**
     * @brief 写入lanes节点
     */
    void write_lanes(pugi::xml_node parent, const Road& road);

    /**
     * @brief 写入laneSection节点
     */
    void write_lane_section(pugi::xml_node parent, const LaneSection& section);

    /**
     * @brief 写入lane节点
     */
    void write_lane(pugi::xml_node parent, const Lane& lane);

    /**
     * @brief 写入lane width
     */
    void write_width(pugi::xml_node parent, const LaneWidth& width);

    std::string error_message_;
    std::string indent_ = "    ";
    pugi::xml_document doc_;
};

}  // namespace map_base
