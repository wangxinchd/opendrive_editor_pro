#pragma once

#include "map_base/geometry/geometry.h"

namespace map_base {

/**
 * @brief 圆弧几何元素
 *
 * 在OpenDRIVE中，圆弧是一种常见的几何元素。
 * 参数方程（局部坐标系）：
 *   x(s) = (1/k) * sin(k * s)
 *   y(s) = (1/k) * (1 - cos(k * s))
 * 其中k为曲率
 */
class Arc : public Geometry {
public:
    /**
     * @brief 构造函数
     * @param s 起始s坐标
     * @param x 起始x坐标
     * @param y 起始y坐标
     * @param heading 起始航向角
     * @param length 圆弧长度
     * @param curvature 曲率（1/半径），可以为正或负
     */
    Arc(double s, double x, double y, double heading, double length, double curvature);

    double length() const override { return length_; }
    void set_length(double length) { length_ = length; }

    double curvature() const { return curvature_; }
    void set_curvature(double curvature) { curvature_ = curvature; }

    Point2d get_point_at(double s) const override;
    double get_heading_at(double s) const override;
    double get_curvature_at(double s) const override;

    std::unique_ptr<Geometry> clone() const override;

private:
    double length_ = 0.0;
    double curvature_ = 0.0;  // 曲率
};

}  // namespace map_base

