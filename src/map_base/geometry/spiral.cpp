#include "map_base/geometry/spiral.h"

#include <cmath>

namespace map_base {

Spiral::Spiral(double s, double x, double y, double heading, double length,
               double curv_start, double curv_end)
    : Geometry(GeometryType::kSpiral, s, x, y, heading),
      length_(length),
      curv_start_(curv_start),
      curv_end_(curv_end) {}

double Spiral::compute_curvature(double s) const {
    if (length_ < 1e-10) {
        return curv_start_;
    }
    return curv_start_ + (curv_end_ - curv_start_) * s / length_;
}

double Spiral::get_curvature_at(double s) const {
    return compute_curvature(s);
}

double Spiral::get_heading_at(double s) const {
    if (length_ < 1e-10) {
        return heading_;
    }

    // 曲率随里程积分得到角度变化
    double delta_k = curv_end_ - curv_start_;
    if (std::abs(delta_k) < 1e-10) {
        // 曲率线性变化但差异很小
        return heading_ + curv_start_ * s;
    }

    // 角度变化 = (k_end^2 - k_start^2) / (2 * delta_k) * s
    double heading_delta = (curv_end_ * curv_end_ - curv_start_ * curv_start_) * s / (2.0 * delta_k);
    return heading_ + heading_delta;
}

Point2d Spiral::get_point_at(double s) const {
    if (length_ < 1e-10 || s < 1e-10) {
        return Point2d(x_, y_);
    }

    // 使用简化近似：假设曲率变化较小
    double avg_curvature = (curv_start_ + compute_curvature(s)) * 0.5;
    double heading_delta = avg_curvature * s;

    // 近似计算
    double cos_h = std::cos(heading_);
    double sin_h = std::sin(heading_);
    double cos_delta = std::cos(heading_delta);
    double sin_delta = std::sin(heading_delta);

    // 简化：使用直线近似 + 曲率修正
    double local_x = s * (cos_h * (1.0 - avg_curvature * s * sin_h / 6.0) -
                          sin_h * avg_curvature * s * cos_h / 6.0);
    double local_y = s * (sin_h * (1.0 + avg_curvature * s * cos_h / 6.0) +
                          cos_h * avg_curvature * s * sin_h / 6.0);

    // 进一步简化：直接使用当前角度
    double current_heading = get_heading_at(s);
    double cos_ch = std::cos(current_heading);
    double sin_ch = std::sin(current_heading);

    double global_x = x_ + s * cos_ch;
    double global_y = y_ + s * sin_ch;

    return Point2d(global_x, global_y);
}

std::unique_ptr<Geometry> Spiral::clone() const {
    return std::make_unique<Spiral>(s_, x_, y_, heading_, length_, curv_start_, curv_end_);
}

}  // namespace map_base

