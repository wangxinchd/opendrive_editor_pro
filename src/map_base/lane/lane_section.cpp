#include "map_base/lane/lane_section.h"

#include <algorithm>

namespace map_base {

LaneSection::LaneSection(double s) : s_(s) {}

void LaneSection::add_lane(LanePtr lane) {
    if (lane) {
        lanes_.push_back(std::move(lane));
    }
}

const Lane* LaneSection::get_lane(int id) const {
    for (const auto& lane : lanes_) {
        if (lane->id() == id) {
            return lane.get();
        }
    }
    return nullptr;
}

Lane* LaneSection::get_lane(int id) {
    for (auto& lane : lanes_) {
        if (lane->id() == id) {
            return lane.get();
        }
    }
    return nullptr;
}

size_t LaneSection::num_left_lanes() const {
    size_t count = 0;
    for (const auto& lane : lanes_) {
        if (lane->id() < 0) {
            ++count;
        }
    }
    return count;
}

size_t LaneSection::num_right_lanes() const {
    size_t count = 0;
    for (const auto& lane : lanes_) {
        if (lane->id() > 0) {
            ++count;
        }
    }
    return count;
}

std::unique_ptr<LaneSection> LaneSection::clone() const {
    auto section = std::make_unique<LaneSection>(s_);
    for (const auto& lane : lanes_) {
        section->add_lane(lane->clone());
    }
    return section;
}

}  // namespace map_base

