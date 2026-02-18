#include "map_base/lane/lane.h"

namespace map_base {

LaneWidth::LaneWidth(double offset, double a, double b, double c, double d)
    : offset_(offset), a_(a), b_(b), c_(c), d_(d) {}

double LaneWidth::get_width_at(double s) const {
    double ds = s - offset_;
    return a_ + b_ * ds + c_ * ds * ds + d_ * ds * ds * ds;
}

std::unique_ptr<LaneWidth> LaneWidth::clone() const {
    return std::make_unique<LaneWidth>(offset_, a_, b_, c_, d_);
}

Lane::Lane(int id) : id_(id) {}

void Lane::add_width(LaneWidthPtr width) {
    if (width) {
        widths_.push_back(std::move(width));
    }
}

const LaneWidth* Lane::get_width(size_t index) const {
    if (index >= widths_.size()) {
        return nullptr;
    }
    return widths_[index].get();
}

LaneWidth* Lane::get_width(size_t index) {
    if (index >= widths_.size()) {
        return nullptr;
    }
    return widths_[index].get();
}

double Lane::get_width_at(double s) const {
    if (widths_.empty()) {
        return 3.5;  // 默认宽度
    }

    // 查找对应的宽度段
    for (size_t i = 0; i < widths_.size(); ++i) {
        const auto& width = widths_[i];
        // 简化：使用第一个宽度段
        return width->get_width_at(s);
    }

    return 3.5;  // 默认宽度
}

std::unique_ptr<Lane> Lane::clone() const {
    auto lane = std::make_unique<Lane>(id_);
    lane->set_type(type_);
    for (const auto& width : widths_) {
        lane->add_width(width->clone());
    }
    return lane;
}

}  // namespace map_base

