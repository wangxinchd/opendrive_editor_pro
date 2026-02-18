#pragma once

#include "map_base/geometry/geometry.h"

namespace map_base {

/**
 * @brief 螺旋线几何元素（回旋曲线）
 *
 * 在OpenDRIVE中，螺旋线用于连接不同曲率的几何元素。
 * 曲率随里程线性变化：k(s) = k_start + (k_end - k_start) * s / length
 *
 * 参数方程（使用Fresnel积分近似）：
 *   x(s) ≈ x0 + s * cos(heading)
 *   y(s) ≈ y0 + s * sin(heading)
 * 精确计算需要使用Fresnel积分
 */
class Spiral : public Geometry {
public:
    /**
     * @brief 构造函数
     * @param s 起始s坐标
     * @param x 起始x坐标
     * @param y 起始y坐标
     * @param heading 起始航向角
     * @param length 螺旋线长度
     * @param curv_start 起始曲率
     * @param curv_end 结束曲率
     */
    Spiral(double s, double x, double y, double heading, double length,
           double curv_start, double curv_end);

    double length() const override { return length_; }
    void set_length(double length) { length_ = length; }

    double curv_start() const { return curv_start_; }
    double curv_end() const { return curv_end_; }
    void set_curv_start(double curv_start) { curv_start_ = curv_start; }
    void set_curv_end(double curv_end) { curv_end_ = curv_end; }

    Point2d get_point_at(double s) const override;
    double get_heading_at(double s) const override;
    double get_curvature_at(double s) const override;

    std::unique_ptr<Geometry> clone() const override;

private:
    /**
     * @brief 计算螺旋线的曲率
     * @param s 里程
     * @return 曲率
     */
    double compute_curvature(double s) const;

    double length_ = 0.0;
    double curv_start_ = 0.0;  // 起始曲率
    double curv_end_ = 0.0;    // 结束曲率
};

}  // namespace map_base

