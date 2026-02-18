#pragma once

#include "map_base/lane/lane.h"

#include <vector>
#include <memory>

namespace map_base {

/**
 * @brief 车道链接
 *
 * 用于描述车道的前驱和后继链接关系
 */
class LaneLink {
public:
    LaneLink() = default;

    int predecessor_id() const { return predecessor_id_; }
    void set_predecessor_id(int id) { predecessor_id_ = id; }

    int successor_id() const { return successor_id_; }
    void set_successor_id(int id) { successor_id_ = id; }

private:
    int predecessor_id_ = 0;  // 前驱车道ID，0表示无链接
    int successor_id_ = 0;   // 后继车道ID，0表示无链接
};

/**
 * @brief 车道段
 *
 * LaneSection是道路的一个纵向段，包含一组车道。
 * 同一车道段内，车道数量保持不变。
 */
class LaneSection {
public:
    LaneSection() = default;
    explicit LaneSection(double s);

    double s() const { return s_; }
    void set_s(double s) { s_ = s; }

    /**
     * @brief 添加车道
     */
    void add_lane(LanePtr lane);

    /**
     * @brief 获取车道数量
     */
    size_t num_lanes() const { return lanes_.size(); }

    /**
     * @brief 获取车道
     */
    const Lane* get_lane(int id) const;
    Lane* get_lane(int id);

    /**
     * @brief 获取所有车道
     */
    const std::vector<LanePtr>& lanes() const { return lanes_; }
    std::vector<LanePtr>& lanes() { return lanes_; }

    /**
     * @brief 获取左侧车道数量
     */
    size_t num_left_lanes() const;

    /**
     * @brief 获取右侧车道数量
     */
    size_t num_right_lanes() const;

    std::unique_ptr<LaneSection> clone() const;

private:
    double s_ = 0.0;  // 起始s坐标
    std::vector<LanePtr> lanes_;
};

using LaneSectionPtr = std::unique_ptr<LaneSection>;

}  // namespace map_base

