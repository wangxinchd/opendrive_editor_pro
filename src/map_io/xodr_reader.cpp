#include "xodr_reader.h"

#include "map_base/geometry/line.h"
#include "map_base/geometry/arc.h"
#include "map_base/geometry/spiral.h"
#include "map_base/geometry/param_poly3.h"
#include "map_base/lane/road.h"
#include "map_base/lane/lane.h"
#include "map_base/lane/lane_section.h"

#include <pugixml.hpp>

namespace map_base {

std::unique_ptr<OpenDriveMap> XodrReader::read(const std::string& file_path) {
    pugi::xml_document doc;
    pugi::xml_parse_result result = doc.load_file(file_path.c_str());

    if (!result) {
        error_message_ = "Failed to parse XML: " + std::string(result.description());
        return nullptr;
    }

    auto map = std::make_unique<OpenDriveMap>();
    // 设置地图名称
    std::string name = file_path.substr(file_path.find_last_of('/') + 1);
    map->set_name(name);
    pugi::xml_node root = doc.child("OpenDRIVE");
    if (!root) {
        error_message_ = "Missing root element: OpenDRIVE";
        return nullptr;
    }

    if (!parse_open_drive(root, *map)) {
        return nullptr;
    }

    return map;
}

std::unique_ptr<OpenDriveMap> XodrReader::read_from_string(const std::string& content) {
    pugi::xml_document doc;
    pugi::xml_parse_result result = doc.load_string(content.c_str());

    if (!result) {
        error_message_ = "Failed to parse XML: " + std::string(result.description());
        return nullptr;
    }

    auto map = std::make_unique<OpenDriveMap>();
    pugi::xml_node root = doc.child("OpenDRIVE");
    if (!root) {
        error_message_ = "Missing root element: OpenDRIVE";
        return nullptr;
    }

    if (!parse_open_drive(root, *map)) {
        return nullptr;
    }

    return map;
}

bool XodrReader::parse_open_drive(const pugi::xml_node& root, OpenDriveMap& map) {
    for (pugi::xml_node child : root) {
        std::string name = child.name();
        if (name == "header") {
            if (!parse_header(child, map)) {
                return false;
            }
        } else if (name == "road") {
            if (!parse_road(child, map)) {
                return false;
            }
        }
    }
    return true;
}

bool XodrReader::parse_header(const pugi::xml_node& node, OpenDriveMap& map) {
    // 读取版本
    pugi::xml_attribute rev_major_attr = node.attribute("revMajor");
    pugi::xml_attribute rev_minor_attr = node.attribute("revMinor");

    if (rev_major_attr && rev_minor_attr) {
        std::string version = std::to_string(rev_major_attr.as_int()) + "." +
                              std::to_string(rev_minor_attr.as_int());
        map.set_version(version);
    }

    // 读取名称
    // pugi::xml_attribute name_attr = node.attribute("name");
    // if (name_attr) {
    //     map.set_name(name_attr.as_string());
    // }

    // 读取geoReference
    pugi::xml_node geo_ref_node = node.child("geoReference");
    if (geo_ref_node) {
        std::string geo_ref = geo_ref_node.text().as_string();
        map.set_geo_reference(geo_ref);
    }

    return true;
}

bool XodrReader::parse_road(const pugi::xml_node& node, OpenDriveMap& map) {
    pugi::xml_attribute id_attr = node.attribute("id");
    if (!id_attr) {
        error_message_ = "Road missing required attribute: id";
        return false;
    }

    auto road = std::make_unique<Road>(id_attr.as_string());

    // 读取名称
    pugi::xml_attribute name_attr = node.attribute("name");
    if (name_attr) {
        road->set_name(name_attr.as_string());
    }

    // 解析子元素
    for (pugi::xml_node child : node) {
        std::string child_name = child.name();
        if (child_name == "link") {
            parse_road_link(child, *road);
        } else if (child_name == "planView") {
            if (!parse_plan_view(child, *road)) {
                return false;
            }
        } else if (child_name == "lanes") {
            if (!parse_lanes(child, *road)) {
                return false;
            }
        }
    }

    map.add_road(std::move(road));
    return true;
}

void XodrReader::parse_road_link(const pugi::xml_node& node, Road& road) {
    for (pugi::xml_node child : node) {
        std::string child_name = child.name();
        if (child_name == "predecessor") {
            pugi::xml_attribute elem_id_attr = child.attribute("elementId");
            pugi::xml_attribute elem_type_attr = child.attribute("elementType");
            if (elem_id_attr) {
                road.link().set_predecessor_element_id(elem_id_attr.as_string());
            }
            if (elem_type_attr) {
                std::string type = elem_type_attr.as_string();
                if (type == "road") {
                    road.link().set_predecessor_type(RoadLink::ElementType::kRoad);
                } else if (type == "junction") {
                    road.link().set_predecessor_type(RoadLink::ElementType::kJunction);
                }
            }
        } else if (child_name == "successor") {
            pugi::xml_attribute elem_id_attr = child.attribute("elementId");
            pugi::xml_attribute elem_type_attr = child.attribute("elementType");
            if (elem_id_attr) {
                road.link().set_successor_element_id(elem_id_attr.as_string());
            }
            if (elem_type_attr) {
                std::string type = elem_type_attr.as_string();
                if (type == "road") {
                    road.link().set_successor_type(RoadLink::ElementType::kRoad);
                } else if (type == "junction") {
                    road.link().set_successor_type(RoadLink::ElementType::kJunction);
                }
            }
        }
    }
}

bool XodrReader::parse_plan_view(const pugi::xml_node& node, Road& road) {
    for (pugi::xml_node child : node) {
        if (std::string(child.name()) == "geometry") {
            if (!parse_geometry(child, road.plan_view())) {
                return false;
            }
        }
    }
    return true;
}

bool XodrReader::parse_geometry(const pugi::xml_node& node, PlanView& plan_view) {
    pugi::xml_attribute s_attr = node.attribute("s");
    pugi::xml_attribute x_attr = node.attribute("x");
    pugi::xml_attribute y_attr = node.attribute("y");
    pugi::xml_attribute hdg_attr = node.attribute("hdg");
    pugi::xml_attribute length_attr = node.attribute("length");

    if (!s_attr || !x_attr || !y_attr || !hdg_attr || !length_attr) {
        error_message_ = "Geometry missing required attributes";
        return false;
    }

    double s = s_attr.as_double();
    double x = x_attr.as_double();
    double y = y_attr.as_double();
    double hdg = hdg_attr.as_double();
    double length = length_attr.as_double();

    GeometryPtr geometry;

    // 检查几何元素类型
    pugi::xml_node line_node = node.child("line");
    if (line_node) {
        geometry = std::make_unique<Line>(s, x, y, hdg, length);
    }

    pugi::xml_node arc_node = node.child("arc");
    if (arc_node) {
        double curvature = arc_node.attribute("curvature").as_double(0.0);
        geometry = std::make_unique<Arc>(s, x, y, hdg, length, curvature);
    }

    pugi::xml_node spiral_node = node.child("spiral");
    if (spiral_node) {
        double curv_start = spiral_node.attribute("curvStart").as_double(0.0);
        double curv_end = spiral_node.attribute("curvEnd").as_double(0.0);
        geometry = std::make_unique<Spiral>(s, x, y, hdg, length, curv_start, curv_end);
    }

    pugi::xml_node poly_node = node.child("paramPoly3");
    if (poly_node) {
        // 读取U方向系数
        double aU = poly_node.attribute("aU").as_double(0.0);
        double bU = poly_node.attribute("bU").as_double(0.0);
        double cU = poly_node.attribute("cU").as_double(0.0);
        double dU = poly_node.attribute("dU").as_double(0.0);

        // 读取V方向系数
        double aV = poly_node.attribute("aV").as_double(0.0);
        double bV = poly_node.attribute("bV").as_double(0.0);
        double cV = poly_node.attribute("cV").as_double(0.0);
        double dV = poly_node.attribute("dV").as_double(0.0);

        // 读取参数范围
        Poly3Range range = Poly3Range::kArcLength;
        pugi::xml_attribute prange_attr = poly_node.attribute("pRange");
        if (prange_attr) {
            std::string prange_str = prange_attr.as_string();
            if (prange_str == "normalized") {
                range = Poly3Range::kNormalized;
            }
        }

        geometry = std::make_unique<ParamPoly3>(s, x, y, hdg, length,
                                           aU, bU, cU, dU,
                                           aV, bV, cV, dV,
                                           range);
    }

    if (geometry) {
        plan_view.add_geometry(std::move(geometry));
    }

    return true;
}

bool XodrReader::parse_lanes(const pugi::xml_node& node, Road& road) {
    for (pugi::xml_node child : node) {
        if (std::string(child.name()) == "laneSection") {
            if (!parse_lane_section(child, road)) {
                return false;
            }
        }
    }
    return true;
}

bool XodrReader::parse_lane_section(const pugi::xml_node& node, Road& road) {
    pugi::xml_attribute s_attr = node.attribute("s");
    if (!s_attr) {
        error_message_ = "LaneSection missing required attribute: s";
        return false;
    }

    double s = s_attr.as_double();
    auto lane_section = std::make_unique<LaneSection>(s);

    // 解析左侧车道
    pugi::xml_node left_node = node.child("left");
    if (left_node) {
        for (pugi::xml_node lane_node : left_node) {
            if (std::string(lane_node.name()) == "lane") {
                auto lane = parse_lane(lane_node);
                if (lane) {
                    lane_section->add_lane(std::move(lane));
                }
            }
        }
    }

    // 解析中心车道
    pugi::xml_node center_node = node.child("center");
    if (center_node) {
        for (pugi::xml_node lane_node : center_node) {
            if (std::string(lane_node.name()) == "lane") {
                auto lane = parse_lane(lane_node);
                if (lane) {
                    lane_section->add_lane(std::move(lane));
                }
            }
        }
    }

    // 解析右侧车道
    pugi::xml_node right_node = node.child("right");
    if (right_node) {
        for (pugi::xml_node lane_node : right_node) {
            if (std::string(lane_node.name()) == "lane") {
                auto lane = parse_lane(lane_node);
                if (lane) {
                    lane_section->add_lane(std::move(lane));
                }
            }
        }
    }

    road.add_lane_section(std::move(lane_section));
    return true;
}

LanePtr XodrReader::parse_lane(const pugi::xml_node& node) {
    pugi::xml_attribute id_attr = node.attribute("id");
    if (!id_attr) {
        error_message_ = "Lane missing required attribute: id";
        return nullptr;
    }

    int id = id_attr.as_int();
    auto lane = std::make_unique<Lane>(id);

    // 解析车道类型
    pugi::xml_attribute type_attr = node.attribute("type");
    if (type_attr) {
        std::string type_str = type_attr.as_string();
        if (type_str == "driving") {
            lane->set_type(LaneType::kDriving);
        } else if (type_str == "stop") {
            lane->set_type(LaneType::kStop);
        } else if (type_str == "shoulder") {
            lane->set_type(LaneType::kShoulder);
        } else if (type_str == "biking") {
            lane->set_type(LaneType::kBiking);
        } else if (type_str == "sidewalk") {
            lane->set_type(LaneType::kSidewalk);
        } else if (type_str == "border") {
            lane->set_type(LaneType::kBorder);
        } else if (type_str == "restricted") {
            lane->set_type(LaneType::kRestricted);
        } else if (type_str == "entry" || type_str == "exit") {
            lane->set_type(LaneType::kEntry);
        } else if (type_str == "onRamp" || type_str == "offRamp") {
            lane->set_type(LaneType::kOnRamp);
        } else if (type_str == "connect") {
            lane->set_type(LaneType::kConnect);
        } else {
            lane->set_type(LaneType::kNone);
        }
    }

    // 解析子元素
    for (pugi::xml_node child : node) {
        std::string child_name = child.name();
        if (child_name == "link") {
            // 解析车道链接（暂时跳过）
        } else if (child_name == "width") {
            auto width = parse_width(child);
            if (width) {
                lane->add_width(std::move(width));
            }
        } else if (child_name == "roadMark") {
            // 解析道路标线（暂时跳过）
        } else if (child_name == "speed") {
            // 解析速度限制（暂时跳过）
        }
    }

    return lane;
}

LaneWidthPtr XodrReader::parse_width(const pugi::xml_node& node) {
    double s_offset = node.attribute("sOffset").as_double(0.0);
    double a = node.attribute("a").as_double(0.0);
    double b = node.attribute("b").as_double(0.0);
    double c = node.attribute("c").as_double(0.0);
    double d = node.attribute("d").as_double(0.0);

    return std::make_unique<LaneWidth>(s_offset, a, b, c, d);
}

}  // namespace map_base
