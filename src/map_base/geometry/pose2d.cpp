#include "map_base/geometry/pose2d.h"

#include <cmath>

namespace map_base {

Point2d Pose2d::local_to_global(const Point2d& local_point) const {
    double cos_h = std::cos(heading_);
    double sin_h = std::sin(heading_);
    double x = local_point.x() * cos_h - local_point.y() * sin_h + position_.x();
    double y = local_point.x() * sin_h + local_point.y() * cos_h + position_.y();
    return Point2d(x, y);
}

Point2d Pose2d::global_to_local(const Point2d& global_point) const {
    double dx = global_point.x() - position_.x();
    double dy = global_point.y() - position_.y();
    double cos_h = std::cos(heading_);
    double sin_h = std::sin(heading_);
    double x = dx * cos_h + dy * sin_h;
    double y = -dx * sin_h + dy * cos_h;
    return Point2d(x, y);
}

Eigen::Matrix3d Pose2d::to_transform_matrix() const {
    double cos_h = std::cos(heading_);
    double sin_h = std::sin(heading_);
    Eigen::Matrix3d matrix;
    matrix << cos_h, -sin_h, position_.x(),
              sin_h,  cos_h, position_.y(),
              0,      0,     1;
    return matrix;
}

}  // namespace map_base

