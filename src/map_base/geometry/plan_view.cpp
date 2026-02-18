#include "map_base/geometry/plan_view.h"

#include <cmath>
#include <algorithm>

namespace map_base {

void PlanView::add_geometry(GeometryPtr geometry) {
    if (!geometry) return;

    // 如果不是第一个几何元素，需要设置起始s坐标
    if (!geometries_.empty()) {
        double last_s = geometries_.back()->s();
        double last_length = geometries_.back()->length();
        geometry->set_s(last_s + last_length);
    } else {
        // 第一个几何元素，s从0开始
        geometry->set_s(0.0);
    }

    geometries_.push_back(std::move(geometry));
}

const Geometry* PlanView::get_geometry(size_t index) const {
    if (index >= geometries_.size()) {
        return nullptr;
    }
    return geometries_[index].get();
}

Geometry* PlanView::get_geometry(size_t index) {
    if (index >= geometries_.size()) {
        return nullptr;
    }
    return geometries_[index].get();
}

double PlanView::length() const {
    if (geometries_.empty()) {
        return 0.0;
    }
    const auto& last = geometries_.back();
    return last->s() + last->length();
}

std::pair<size_t, double> PlanView::find_geometry_index(double s) const {
    if (geometries_.empty() || s < 0) {
        return {0, 0.0};
    }

    // 简单线性查找，实际可以用二分查找优化
    for (size_t i = 0; i < geometries_.size(); ++i) {
        double geom_s = geometries_[i]->s();
        double geom_length = geometries_[i]->length();

        if (s >= geom_s && s < geom_s + geom_length) {
            return {i, s - geom_s};
        }
    }

    // 超出范围，返回最后一个几何元素
    size_t last_idx = geometries_.size() - 1;
    return {last_idx, geometries_[last_idx]->length()};
}

Point2d PlanView::get_point_at(double s) const {
    if (geometries_.empty()) {
        return Point2d(0.0, 0.0);
    }

    if (s < 0) {
        return geometries_.front()->get_point_at(0.0);
    }

    auto [index, local_s] = find_geometry_index(s);
    return geometries_[index]->get_point_at(local_s);
}

double PlanView::get_heading_at(double s) const {
    if (geometries_.empty()) {
        return 0.0;
    }

    if (s < 0) {
        return geometries_.front()->get_heading_at(0.0);
    }

    auto [index, local_s] = find_geometry_index(s);
    return geometries_[index]->get_heading_at(local_s);
}

double PlanView::get_curvature_at(double s) const {
    if (geometries_.empty()) {
        return 0.0;
    }

    if (s < 0) {
        return geometries_.front()->get_curvature_at(0.0);
    }

    auto [index, local_s] = find_geometry_index(s);
    return geometries_[index]->get_curvature_at(local_s);
}

void PlanView::clear() {
    geometries_.clear();
}

std::unique_ptr<PlanView> PlanView::clone() const {
    auto plan_view = std::make_unique<PlanView>();
    for (const auto& geom : geometries_) {
        if (geom) {
            plan_view->add_geometry(geom->clone());
        }
    }
    return plan_view;
}

}  // namespace map_base

