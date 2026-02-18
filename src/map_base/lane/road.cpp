#include "map_base/lane/road.h"

namespace map_base {

Road::Road(const std::string& id) : id_(id) {}

void Road::add_lane_section(LaneSectionPtr lane_section) {
    if (lane_section) {
        lane_sections_.push_back(std::move(lane_section));
    }
}

const LaneSection* Road::get_lane_section(size_t index) const {
    if (index >= lane_sections_.size()) {
        return nullptr;
    }
    return lane_sections_[index].get();
}

LaneSection* Road::get_lane_section(size_t index) {
    if (index >= lane_sections_.size()) {
        return nullptr;
    }
    return lane_sections_[index].get();
}

double Road::length() const {
    return plan_view_.length();
}

const LaneSection* Road::get_lane_section_at(double s) const {
    for (const auto& section : lane_sections_) {
        if (s >= section->s()) {
            return section.get();
        }
    }
    return lane_sections_.empty() ? nullptr : lane_sections_.back().get();
}

LaneSection* Road::get_lane_section_at(double s) {
    for (auto& section : lane_sections_) {
        if (s >= section->s()) {
            return section.get();
        }
    }
    return lane_sections_.empty() ? nullptr : lane_sections_.back().get();
}

LaneSectionPtr Road::remove_lane_section(size_t index) {
    if (index >= lane_sections_.size()) {
        return nullptr;
    }
    LaneSectionPtr removed = std::move(lane_sections_[index]);
    lane_sections_.erase(lane_sections_.begin() + index);
    return removed;
}

std::unique_ptr<Road> Road::clone() const {
    auto road = std::make_unique<Road>(id_);
    road->set_name(name_);

    // 克隆PlanView
    auto pv = plan_view().clone();
    for (size_t i = 0; i < pv->num_geometries(); ++i) {
        auto* geom = pv->get_geometry(i);
        if (geom) {
            road->plan_view().add_geometry(geom->clone());
        }
    }

    // 克隆车道段
    for (const auto& section : lane_sections_) {
        road->add_lane_section(section->clone());
    }

    return road;
}

}  // namespace map_base

