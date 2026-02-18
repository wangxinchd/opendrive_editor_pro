#pragma once

#include "map_base/geometry/plan_view.h"
#include "map_base/lane/lane_section.h"

#include <string>
#include <memory>
#include <vector>

namespace map_base {

/**
 * @brief 道路链接
 *
 * 用于描述道路的前驱和后继链接关系
 */
class RoadLink {
public:
    RoadLink() = default;

    const std::string& predecessor_element_id() const { return predecessor_element_id_; }
    void set_predecessor_element_id(const std::string& id) { predecessor_element_id_ = id; }

    const std::string& successor_element_id() const { return successor_element_id_; }
    void set_successor_element_id(const std::string& id) { successor_element_id_ = id; }

    enum class ElementType {
        kRoad,
        kJunction
    };

    ElementType predecessor_type() const { return predecessor_type_; }
    void set_predecessor_type(ElementType type) { predecessor_type_ = type; }

    ElementType successor_type() const { return successor_type_; }
    void set_successor_type(ElementType type) { successor_type_ = type; }

private:
    std::string predecessor_element_id_;
    std::string successor_element_id_;
    ElementType predecessor_type_ = ElementType::kRoad;
    ElementType successor_type_ = ElementType::kRoad;
};

/**
 * @brief 道路
 *
 * Road是OpenDRIVE中的核心元素，包含：
 * - PlanView：道路平面几何
 * - LaneSection：车道段
 * - 链接信息
 */
class Road {
public:
    Road() = default;
    explicit Road(const std::string& id);

    const std::string& id() const { return id_; }
    void set_id(const std::string& id) { id_ = id; }

    const std::string& name() const { return name_; }
    void set_name(const std::string& name) { name_ = name; }

    /**
     * @brief 获取PlanView
     */
    PlanView& plan_view() { return plan_view_; }
    const PlanView& plan_view() const { return plan_view_; }

    /**
     * @brief 添加车道段
     */
    void add_lane_section(LaneSectionPtr lane_section);

    /**
     * @brief 获取车道段数量
     */
    size_t num_lane_sections() const { return lane_sections_.size(); }

    /**
     * @brief 获取车道段
     */
    const LaneSection* get_lane_section(size_t index) const;
    LaneSection* get_lane_section(size_t index);

    /**
     * @brief 获取所有车道段
     */
    const std::vector<LaneSectionPtr>& lane_sections() const { return lane_sections_; }
    std::vector<LaneSectionPtr>& lane_sections() { return lane_sections_; }

    /**
     * @brief 删除车道段
     * @param index 车道段索引
     * @return 被删除的车道段，如果索引无效返回nullptr
     */
    LaneSectionPtr remove_lane_section(size_t index);

    /**
     * @brief 获取道路长度
     */
    double length() const;

    /**
     * @brief 获取道路链接
     */
    RoadLink& link() { return link_; }
    const RoadLink& link() const { return link_; }

    /**
     * @brief 根据s坐标获取对应的车道段
     */
    const LaneSection* get_lane_section_at(double s) const;
    LaneSection* get_lane_section_at(double s);

    std::unique_ptr<Road> clone() const;

private:
    std::string id_;
    std::string name_;
    PlanView plan_view_;
    std::vector<LaneSectionPtr> lane_sections_;
    RoadLink link_;
};

using RoadPtr = std::unique_ptr<Road>;

}  // namespace map_base

