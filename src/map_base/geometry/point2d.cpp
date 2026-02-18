#include "map_base/geometry/point2d.h"

#include <cmath>

namespace map_base {

double Point2d::distance_to(const Point2d& other) const {
    return std::sqrt(squared_distance_to(other));
}

double Point2d::squared_distance_to(const Point2d& other) const {
    double dx = x_ - other.x_;
    double dy = y_ - other.y_;
    return dx * dx + dy * dy;
}

}  // namespace map_base

