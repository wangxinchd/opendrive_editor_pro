#include "map_base/geometry/line.h"

#include <cmath>

namespace map_base {

Line::Line(double s, double x, double y, double heading, double length)
    : Geometry(GeometryType::kLine, s, x, y, heading), length_(length) {}

Point2d Line::get_point_at(double s) const {
    double cos_h = std::cos(heading_);
    double sin_h = std::sin(heading_);
    return Point2d(x_ + s * cos_h, y_ + s * sin_h);
}

double Line::get_heading_at(double s) const {
    (void)s;  // 未使用
    return heading_;
}

double Line::get_curvature_at(double s) const {
    (void)s;  // 直线的曲率为0
    return 0.0;
}

std::unique_ptr<Geometry> Line::clone() const {
    return std::make_unique<Line>(s_, x_, y_, heading_, length_);
}

}  // namespace map_base

