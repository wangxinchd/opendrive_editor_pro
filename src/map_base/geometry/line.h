#pragma once

#include "map_base/geometry/geometry.h"

namespace map_base {

/**
 * @brief 直线几何元素
 *
 * 在OpenDRIVE中，直线是最基本的几何元素。
 * 参数方程：x(s) = x0 + s * cos(heading)
 *          y(s) = y0 + s * sin(heading)
 */
class Line : public Geometry {
public:
    /**
     * @brief 构造函数
     * @param s 起始s坐标
     * @param x 起始x坐标
     * @param y 起始y坐标
     * @param heading 起始航向角
     * @param length 直线长度
     */
    Line(double s, double x, double y, double heading, double length);

    double length() const override { return length_; }
    void set_length(double length) { length_ = length; }

    Point2d get_point_at(double s) const override;
    double get_heading_at(double s) const override;
    double get_curvature_at(double s) const override;

    std::unique_ptr<Geometry> clone() const override;

private:
    double length_ = 0.0;
};

}  // namespace map_base

