#include "editor/validation_engine.h"

#include <cmath>
#include <algorithm>

#include "map_base/lane/road.h"
#include "map_base/lane/lane_section.h"
#include "map_base/lane/lane.h"

namespace editor {

// ============ EditorValidationError ============

std::string EditorValidationError::to_string() const {
    std::string sev_str;
    switch (severity) {
        case Severity::ERROR:   sev_str = "ERROR"; break;
        case Severity::WARNING: sev_str = "WARNING"; break;
        case Severity::INFO:    sev_str = "INFO"; break;
    }
    return "[" + sev_str + "] " + code + " at " + location + ": " + message;
}

// ============ EditorValidationResult ============

void EditorValidationResult::AddError(const std::string& message,
                                     const std::string& location,
                                     const std::string& code) {
    EditorValidationError error;
    error.severity = EditorValidationError::Severity::ERROR;
    error.message = message;
    error.location = location;
    error.code = code.empty() ? "E" + std::to_string(errors.size() + 1) : code;
    errors.push_back(error);
}

void EditorValidationResult::AddWarning(const std::string& message,
                                       const std::string& location,
                                       const std::string& code) {
    EditorValidationError error;
    error.severity = EditorValidationError::Severity::WARNING;
    error.message = message;
    error.location = location;
    error.code = code.empty() ? "W" + std::to_string(warnings.size() + 1) : code;
    warnings.push_back(error);
}

void EditorValidationResult::AddInfo(const std::string& message,
                                     const std::string& location,
                                     const std::string& code) {
    EditorValidationError error;
    error.severity = EditorValidationError::Severity::INFO;
    error.message = message;
    error.location = location;
    error.code = code.empty() ? "I" + std::to_string(infos.size() + 1) : code;
    infos.push_back(error);
}

// ============ ValidationEngine ============

EditorValidationResult ValidationEngine::Validate(const map_base::OpenDriveMap& map) {
    EditorValidationResult result;

    // 验证道路数量
    if (map.num_roads() == 0) {
        AddWarning(result, "Map has no roads", "W001");
    }

    // 验证每条道路
    for (size_t i = 0; i < map.num_roads(); ++i) {
        const auto* road = map.get_road(i);
        if (road) {
            auto road_result = ValidateRoad(*road);
            // 合并结果
            result.errors.insert(result.errors.end(),
                road_result.errors.begin(), road_result.errors.end());
            result.warnings.insert(result.warnings.end(),
                road_result.warnings.begin(), road_result.warnings.end());
            result.infos.insert(result.infos.end(),
                road_result.infos.begin(), road_result.infos.end());
        }
    }

    // 验证道路链接
    auto links_result = ValidateRoadLinks(map);
    result.errors.insert(result.errors.end(),
        links_result.errors.begin(), links_result.errors.end());
    result.warnings.insert(result.warnings.end(),
        links_result.warnings.begin(), links_result.warnings.end());

    // 验证道路连续性
    auto continuity_result = ValidateRoadContinuity(map);
    result.warnings.insert(result.warnings.end(),
        continuity_result.warnings.begin(), continuity_result.warnings.end());

    return result;
}

EditorValidationResult ValidationEngine::ValidateRoad(const map_base::Road& road) {
    EditorValidationResult result;

    std::string road_path = "Road:" + road.id();

    // 验证道路ID
    if (road.id().empty()) {
        AddError(result, "Road missing required attribute: id", road_path, "E101");
    }

    // 验证道路名称
    if (road.name().empty()) {
        AddWarning(result, "Road has no name", road_path, "W101");
    }

    // 验证PlanView
    auto plan_view_result = ValidateGeometry(road.plan_view());
    result.errors.insert(result.errors.end(),
        plan_view_result.errors.begin(), plan_view_result.errors.end());
    result.warnings.insert(result.warnings.end(),
        plan_view_result.warnings.begin(), plan_view_result.warnings.end());

    // 验证车道段
    if (road.num_lane_sections() == 0) {
        AddError(result, "Road has no lane sections", road_path, "E102");
    }

    // 验证车道连接性
    auto connectivity_result = ValidateLaneConnectivity(road);
    result.warnings.insert(result.warnings.end(),
        connectivity_result.warnings.begin(), connectivity_result.warnings.end());

    // 验证道路长度
    if (road.length() <= 0) {
        AddError(result, "Road length must be positive", road_path, "E103");
    }

    return result;
}

EditorValidationResult ValidationEngine::ValidateLaneConnectivity(const map_base::Road& road) {
    EditorValidationResult result;

    std::string road_path = "Road:" + road.id();

    // 检查车道段中的车道连续性
    for (size_t i = 0; i < road.num_lane_sections(); ++i) {
        const auto* section = road.get_lane_section(i);
        if (!section) continue;

        std::string section_path = road_path + "/LaneSection:" + std::to_string(i);

        // 检查是否有中心车道
        const auto* center_lane = section->get_lane(0);
        if (!center_lane) {
            AddWarning(result, "Lane section missing center lane (id=0)", section_path, "W201");
        }

        // 检查车道宽度是否覆盖整个车道段
        for (const auto& lane : section->lanes()) {
            if (!lane) continue;
            if (lane->num_widths() == 0 && lane->id() != 0) {
                // 中心车道不需要宽度
                std::string lane_path = section_path + "/Lane:" + std::to_string(lane->id());
                AddWarning(result, "Lane has no width definition", lane_path, "W202");
            }
        }
    }

    return result;
}

EditorValidationResult ValidationEngine::ValidateJunction(const map_base::Junction& junction) {
    EditorValidationResult result;

    std::string junction_path = "Junction:" + junction.id();

    // 验证交叉口ID
    if (junction.id().empty()) {
        AddError(result, "Junction missing required attribute: id", junction_path, "E301");
    }

    // 验证交叉口名称
    if (junction.name().empty()) {
        AddWarning(result, "Junction has no name", junction_path, "W301");
    }

    // 验证连接道
    // TODO: 实现 Junction 类的完整验证

    return result;
}

EditorValidationResult ValidationEngine::ValidateGeometry(const map_base::PlanView& plan_view) {
    EditorValidationResult result;

    std::string path = "PlanView";

    // 验证是否有几何元素
    if (plan_view.num_geometries() == 0) {
        AddError(result, "PlanView has no geometry elements", path, "E401");
        return result;
    }

    // 验证几何元素
    for (size_t i = 0; i < plan_view.num_geometries(); ++i) {
        const auto* geom = plan_view.get_geometry(i);
        if (!geom) {
            AddError(result, "Null geometry element at index " + std::to_string(i),
                path + "/Geometry[" + std::to_string(i) + "]", "E402");
            continue;
        }

        std::string geom_path = path + "/Geometry[" + std::to_string(i) + "]";

        // 验证几何长度
        if (geom->length() <= 0) {
            AddError(result, "Geometry length must be positive",
                geom_path, "E403");
        }

        // 验证坐标
        if (std::isnan(geom->x()) || std::isnan(geom->y())) {
            AddError(result, "Geometry has invalid coordinates",
                geom_path, "E404");
        }
    }

    // 验证几何元素连续性
    for (size_t i = 0; i < plan_view.num_geometries() - 1; ++i) {
        const auto* geom1 = plan_view.get_geometry(i);
        const auto* geom2 = plan_view.get_geometry(i + 1);
        if (geom1 && geom2) {
            double expected_s = geom1->s() + geom1->length();
            if (std::abs(geom2->s() - expected_s) > 1e-6) {
                AddWarning(result, "Geometry elements are not continuous at index " + std::to_string(i),
                    path, "W401");
            }
        }
    }

    return result;
}

EditorValidationResult ValidationEngine::ValidateRoadLinks(const map_base::OpenDriveMap& map) {
    EditorValidationResult result;

    // 验证每条道路的前驱/后继连接
    for (size_t i = 0; i < map.num_roads(); ++i) {
        const auto* road = map.get_road(i);
        if (!road) continue;

        std::string road_path = "Road:" + road->id();
        const auto& link = road->link();

        // 检查前驱道路是否存在
        if (!link.predecessor_element_id().empty()) {
            bool found = false;
            for (size_t j = 0; j < map.num_roads(); ++j) {
                const auto* other_road = map.get_road(j);
                if (other_road && other_road->id() == link.predecessor_element_id()) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                AddWarning(result, "Predecessor road '" + link.predecessor_element_id() + "' does not exist",
                    road_path + "/link/predecessor", "W501");
            }
        }

        // 检查后继道路是否存在
        if (!link.successor_element_id().empty()) {
            bool found = false;
            for (size_t j = 0; j < map.num_roads(); ++j) {
                const auto* other_road = map.get_road(j);
                if (other_road && other_road->id() == link.successor_element_id()) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                AddWarning(result, "Successor road '" + link.successor_element_id() + "' does not exist",
                    road_path + "/link/successor", "W502");
            }
        }
    }

    return result;
}

EditorValidationResult ValidationEngine::ValidateRoadContinuity(const map_base::OpenDriveMap& map) {
    EditorValidationResult result;

    // 检查相连道路的几何连续性
    for (size_t i = 0; i < map.num_roads(); ++i) {
        const auto* road = map.get_road(i);
        if (!road) continue;

        const auto& link = road->link();

        // 检查后继连接的道路
        if (!link.successor_element_id().empty()) {
            for (size_t j = 0; j < map.num_roads(); ++j) {
                const auto* successor_road = map.get_road(j);
                if (!successor_road || successor_road->id() != link.successor_element_id()) {
                    continue;
                }

                // 获取当前道路终点
                const auto& pv1 = road->plan_view();
                if (pv1.num_geometries() == 0) continue;
                const auto* last_geom = pv1.get_geometry(pv1.num_geometries() - 1);
                if (!last_geom) continue;
                auto end_point = last_geom->get_point_at(last_geom->length());
                auto end_heading = last_geom->get_heading_at(last_geom->length());

                // 获取后继道路起点
                const auto& pv2 = successor_road->plan_view();
                if (pv2.num_geometries() == 0) continue;
                const auto* first_geom = pv2.get_geometry(0);
                if (!first_geom) continue;
                auto start_point = first_geom->get_point_at(0.0);
                auto start_heading = first_geom->get_heading_at(0.0);

                // 检查位置连续性
                double dist = std::sqrt(std::pow(end_point.x() - start_point.x(), 2) +
                                      std::pow(end_point.y() - start_point.y(), 2));
                if (dist > 0.1) {  // 10cm 容差
                    AddWarning(result, "Road connection is not continuous: distance = " + std::to_string(dist) + "m",
                        "Road:" + road->id(), "W601");
                }

                // 检查航向连续性
                double heading_diff = std::abs(end_heading - start_heading);
                // 归一化到 [-PI, PI]
                while (heading_diff > M_PI) heading_diff -= 2 * M_PI;
                while (heading_diff < -M_PI) heading_diff += 2 * M_PI;
                if (std::abs(heading_diff) > 0.1) {  // ~5.7度容差
                    AddWarning(result, "Road connection heading discontinuity: " + std::to_string(heading_diff) + " rad",
                        "Road:" + road->id(), "W602");
                }

                break;
            }
        }
    }

    return result;
}

// ============ 私有方法 ============

void ValidationEngine::AddError(EditorValidationResult& result,
                                const std::string& message,
                                const std::string& location,
                                const std::string& code) {
    result.AddError(message, location, code);
}

void ValidationEngine::AddWarning(EditorValidationResult& result,
                                  const std::string& message,
                                  const std::string& location,
                                  const std::string& code) {
    result.AddWarning(message, location, code);
}

void ValidationEngine::AddInfo(EditorValidationResult& result,
                              const std::string& message,
                              const std::string& location,
                              const std::string& code) {
    result.AddInfo(message, location, code);
}

}  // namespace editor










