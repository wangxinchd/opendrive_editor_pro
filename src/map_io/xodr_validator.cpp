#include "xodr_validator.h"

#include "map_base/lane/road.h"
#include "map_base/lane/lane_section.h"
#include "map_base/lane/lane.h"

#include <cmath>
#include <algorithm>

namespace map_base {

std::vector<ValidationError> XodrValidator::validate(const OpenDriveMap& map) {
    errors_.clear();

    // 验证地图基本信息
    if (map.num_roads() == 0) {
        add_warning("Map has no roads", "/OpenDRIVE");
    }

    // 验证每条道路
    for (size_t i = 0; i < map.num_roads(); ++i) {
        const auto* road = map.get_road(i);
        if (road) {
            validate_road(*road, road->id());
        }
    }

    return errors_;
}

bool XodrValidator::has_errors() const {
    for (const auto& error : errors_) {
        if (error.severity == ValidationError::Severity::kError) {
            return true;
        }
    }
    return false;
}

bool XodrValidator::has_warnings() const {
    for (const auto& error : errors_) {
        if (error.severity == ValidationError::Severity::kWarning) {
            return true;
        }
    }
    return false;
}

size_t XodrValidator::error_count() const {
    size_t count = 0;
    for (const auto& error : errors_) {
        if (error.severity == ValidationError::Severity::kError) {
            ++count;
        }
    }
    return count;
}

size_t XodrValidator::warning_count() const {
    size_t count = 0;
    for (const auto& error : errors_) {
        if (error.severity == ValidationError::Severity::kWarning) {
            ++count;
        }
    }
    return count;
}

void XodrValidator::clear() {
    errors_.clear();
}

void XodrValidator::validate_road(const Road& road, const std::string& road_id) {
    std::string path = "/OpenDRIVE/road[@id=\"" + road_id + "\"]";

    // 验证道路ID
    if (road.id().empty()) {
        add_error("Road missing required attribute: id", path);
    }

    // 验证PlanView
    validate_plan_view(road);

    // 验证车道段
    validate_lane_sections(road);

    // 验证道路长度
    double length = road.length();
    if (length <= 0) {
        add_error("Road length must be positive", path + "/@length");
    }
}

void XodrValidator::validate_plan_view(const Road& road) {
    std::string path = "/OpenDRIVE/road[@id=\"" + road.id() + "\"]/planView";

    const auto& plan_view = road.plan_view();

    // 验证是否有几何元素
    if (plan_view.empty()) {
        add_error("PlanView has no geometry elements", path);
        return;
    }

    // 验证几何元素数量和长度
    double total_length = 0.0;
    for (size_t i = 0; i < plan_view.num_geometries(); ++i) {
        const auto* geom = plan_view.get_geometry(i);
        if (!geom) {
            add_error("Null geometry element at index " + std::to_string(i), path);
            continue;
        }

        if (geom->length() <= 0) {
            add_error("Geometry length must be positive", path + "/geometry[" + std::to_string(i) + "]/@length");
        }

        total_length += geom->length();
    }

    // 检查几何元素是否连续
    for (size_t i = 0; i < plan_view.num_geometries() - 1; ++i) {
        const auto* geom1 = plan_view.get_geometry(i);
        const auto* geom2 = plan_view.get_geometry(i + 1);
        if (geom1 && geom2) {
            double expected_s = geom1->s() + geom1->length();
            if (std::abs(geom2->s() - expected_s) > 1e-6) {
                add_warning("Geometry elements are not continuous at index " + std::to_string(i), path);
            }
        }
    }
}

void XodrValidator::validate_lane_sections(const Road& road) {
    std::string path = "/OpenDRIVE/road[@id=\"" + road.id() + "\"]/lanes";

    const auto& lane_sections = road.lane_sections();

    // 验证是否有车道段
    if (lane_sections.empty()) {
        add_error("Road has no lane sections", path);
        return;
    }

    // 验证车道段s坐标
    for (size_t i = 0; i < lane_sections.size(); ++i) {
        const auto* section = lane_sections[i].get();
        if (!section) {
            add_error("Null lane section at index " + std::to_string(i), path);
            continue;
        }

        std::string section_path = path + "/laneSection[" + std::to_string(i) + "]";

        // 验证车道
        for (const auto& lane : section->lanes()) {
            if (lane) {
                validate_lane(*lane, section_path);
            }
        }
    }
}

void XodrValidator::validate_lane(const Lane& lane, const std::string& section_path) {
    std::string lane_path = section_path + "/lane[@id=\"" + std::to_string(lane.id()) + "\"]";

    // 验证车道ID
    // ID = 0 表示中心车道
    // ID < 0 表示左侧车道
    // ID > 0 表示右侧车道

    // 验证车道类型
    if (lane.type() == LaneType::kNone) {
        add_warning("Lane type is 'none'", lane_path + "/@type");
    }

    // 验证车道宽度
    if (lane.num_widths() == 0) {
        add_warning("Lane has no width definition", lane_path);
    } else {
        for (size_t i = 0; i < lane.num_widths(); ++i) {
            const auto* width = lane.get_width(i);
            if (width) {
                // 验证宽度系数
                if (width->a() < 0) {
                    add_error("Lane width coefficient 'a' must be non-negative", lane_path + "/width[" + std::to_string(i) + "]/@a");
                }
            }
        }
    }
}

void XodrValidator::add_error(const std::string& message, const std::string& path) {
    ValidationError error;
    error.severity = ValidationError::Severity::kError;
    error.message = message;
    error.path = path;
    errors_.push_back(error);
}

void XodrValidator::add_warning(const std::string& message, const std::string& path) {
    ValidationError error;
    error.severity = ValidationError::Severity::kWarning;
    error.message = message;
    error.path = path;
    errors_.push_back(error);
}

}  // namespace map_base
