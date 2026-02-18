#pragma once

#include "map_base/lane/road.h"
#include "map_base/junction.h"

#include <string>
#include <memory>
#include <vector>

namespace map_base {

/**
 * @brief OpenDRIVE地图根类
 *
 * 整个OpenDRIVE地图的根节点，包含所有道路和路口
 */
class OpenDriveMap {
public:
    OpenDriveMap() = default;

    /**
     * @brief 添加道路
     */
    void add_road(RoadPtr road);

    /**
     * @brief 删除道路
     * @param index 道路索引
     * @return 被删除的道路，如果索引无效返回nullptr
     */
    RoadPtr remove_road(size_t index);

    /**
     * @brief 删除道路
     * @param road_id 道路ID
     * @return 被删除的道路，如果未找到返回nullptr
     */
    RoadPtr remove_road(const std::string& road_id);

    /**
     * @brief 获取道路数量
     */
    size_t num_roads() const { return roads_.size(); }

    /**
     * @brief 获取道路
     */
    const Road* get_road(const std::string& id) const;
    Road* get_road(const std::string& id);

    /**
     * @brief 根据索引获取道路
     */
    const Road* get_road(size_t index) const;
    Road* get_road(size_t index);

    /**
     * @brief 获取所有道路
     */
    const std::vector<RoadPtr>& roads() const { return roads_; }
    std::vector<RoadPtr>& roads() { return roads_; }

    /**
     * @brief 清除所有数据
     */
    void clear();

    /**
     * @brief 判断是否为空
     */
    bool empty() const { return roads_.empty(); }

    /**
     * @brief 获取地图名称
     */
    const std::string& name() const { return name_; }
    void set_name(const std::string& name) { name_ = name; }

    /**
     * @brief 获取地图版本
     */
    const std::string& version() const { return version_; }
    void set_version(const std::string& version) { version_ = version; }

    /**
     * @brief 获取地理参考信息
     */
    const std::string& geo_reference() const { return geo_reference_; }
    void set_geo_reference(const std::string& geo_reference) { geo_reference_ = geo_reference; }

    std::unique_ptr<OpenDriveMap> clone() const;

    /**
     * @brief 调试函数：将地图信息导出到文本文件
     * @param output_dir 输出目录
     */
    void dump(const std::string& output_dir) const;

private:
    std::string name_;
    std::string version_ = "1.6";  // 默认版本
    std::string geo_reference_;    // WKT格式的地理参考
    std::vector<RoadPtr> roads_;
};

using OpenDriveMapPtr = std::unique_ptr<OpenDriveMap>;

}  // namespace map_base

