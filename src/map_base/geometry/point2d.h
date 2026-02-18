#pragma once

#include <Eigen/Dense>

namespace map_base {

/**
 * @brief 2D点
 */
class Point2d {
public:
    Point2d() = default;
    Point2d(double x, double y) : x_(x), y_(y) {}

    double x() const { return x_; }
    double y() const { return y_; }
    void set_x(double x) { x_ = x; }
    void set_y(double y) { y_ = y; }

    Eigen::Vector2d to_eigen() const { return Eigen::Vector2d(x_, y_); }

    Point2d operator+(const Point2d& other) const {
        return Point2d(x_ + other.x_, y_ + other.y_);
    }

    Point2d operator-(const Point2d& other) const {
        return Point2d(x_ - other.x_, y_ - other.y_);
    }

    Point2d operator*(double scalar) const {
        return Point2d(x_ * scalar, y_ * scalar);
    }

    double distance_to(const Point2d& other) const;
    double squared_distance_to(const Point2d& other) const;

private:
    double x_ = 0.0;
    double y_ = 0.0;
};

}  // namespace map_base

