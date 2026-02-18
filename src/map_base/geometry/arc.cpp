#include "map_base/geometry/arc.h"

#include <cmath>

namespace map_base {

Arc::Arc(double s, double x, double y, double heading, double length, double curvature)
    : Geometry(GeometryType::kArc, s, x, y, heading),
      length_(length),
      curvature_(curvature) {}

Point2d Arc::get_point_at(double s) const {
    if (std::abs(curvature_) < 1e-10) {
        // 曲率接近0，退化为直线
        double cos_h = std::cos(heading_);
        double sin_h = std::sin(heading_);
        return Point2d(x_ + s * cos_h, y_ + s * sin_h);
    }

    double k = curvature_;
    double sin_k0 = std::sin(heading_);
    double cos_k0 = std::cos(heading_);

    // 在局部坐标系中的点
    double local_x = (1.0 / k) * std::sin(k * s);
    double local_y = (1.0 / k) * (1.0 - std::cos(k * s));

    // 转换到全局坐标系
    double global_x = x_ + local_x * cos_k0 - local_y * sin_k0;
    double global_y = y_ + local_x * sin_k0 + local_y * cos_k0;

    return Point2d(global_x, global_y);
}

double Arc::get_heading_at(double s) const {
    if (std::abs(curvature_) < 1e-10) {
        return heading_;
    }
    return heading_ + curvature_ * s;
}

double Arc::get_curvature_at(double s) const {
    (void)s;  // 圆弧曲率为常数
    return curvature_;
}

std::unique_ptr<Geometry> Arc::clone() const {
    return std::make_unique<Arc>(s_, x_, y_, heading_, length_, curvature_);
}

}  // namespace map_base

