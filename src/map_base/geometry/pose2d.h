#pragma once

#include "map_base/geometry/point2d.h"

namespace map_base {

/**
 * @brief 2D姿态（位置+航向角）
 */
class Pose2d {
public:
    Pose2d() = default;
    Pose2d(double x, double y, double heading)
        : position_(x, y), heading_(heading) {}
    explicit Pose2d(const Point2d& position, double heading = 0.0)
        : position_(position), heading_(heading) {}

    const Point2d& position() const { return position_; }
    Point2d& position() { return position_; }
    double x() const { return position_.x(); }
    double y() const { return position_.y(); }
    double heading() const { return heading_; }
    void set_heading(double heading) { heading_ = heading; }

    /**
     * @brief 将局部坐标转换为全局坐标
     */
    Point2d local_to_global(const Point2d& local_point) const;

    /**
     * @brief 将全局坐标转换为局部坐标
     */
    Point2d global_to_local(const Point2d& global_point) const;

    /**
     * @brief 变换矩阵到Eigen
     */
    Eigen::Matrix3d to_transform_matrix() const;

private:
    Point2d position_;
    double heading_ = 0.0;  // 弧度
};

}  // namespace map_base

