#pragma once

#include "map_base/geometry/geometry.h"

#include <vector>
#include <memory>

namespace map_base {

/**
 * @brief PlanView - 道路平面几何视图
 *
 * PlanView存储道路的中心线几何信息，包含多个几何元素（Line, Arc, Spiral, Poly3）。
 * 几何元素按顺序连接，共同构成道路的平面形状。
 */
class PlanView {
public:
    PlanView() = default;

    /**
     * @brief 添加几何元素
     * @param geometry 几何元素指针
     */
    void add_geometry(GeometryPtr geometry);

    /**
     * @brief 获取几何元素数量
     */
    size_t num_geometries() const { return geometries_.size(); }

    /**
     * @brief 获取指定索引的几何元素
     */
    const Geometry* get_geometry(size_t index) const;
    Geometry* get_geometry(size_t index);

    /**
     * @brief 获取总长度
     */
    double length() const;

    /**
     * @brief 获取在s位置对应的全局坐标点
     * @param s 距离道路起点的里程
     * @return 全局坐标系下的点
     */
    Point2d get_point_at(double s) const;

    /**
     * @brief 获取在s位置对应的航向角
     * @param s 距离道路起点的里程
     * @return 弧度制的航向角
     */
    double get_heading_at(double s) const;

    /**
     * @brief 获取在s位置对应的曲率
     * @param s 距离道路起点的里程
     * @return 曲率值
     */
    double get_curvature_at(double s) const;

    /**
     * @brief 清除所有几何元素
     */
    void clear();

    /**
     * @brief 克隆PlanView
     */
    std::unique_ptr<PlanView> clone() const;

    /**
     * @brief 判断是否为空
     */
    bool empty() const { return geometries_.empty(); }

private:
    /**
     * @brief 查找指定s位置对应的几何元素索引
     * @param s 距离道路起点的里程
     * @return 几何元素索引和局部s坐标
     */
    std::pair<size_t, double> find_geometry_index(double s) const;

    std::vector<GeometryPtr> geometries_;
};

}  // namespace map_base

