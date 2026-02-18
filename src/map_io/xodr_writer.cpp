#include "xodr_writer.h"

#include "map_base/geometry/line.h"
#include "map_base/geometry/arc.h"
#include "map_base/geometry/spiral.h"
#include "map_base/geometry/param_poly3.h"

#include <pugixml.hpp>
#include <sstream>
#include <iomanip>
#include <ctime>

namespace map_base {

bool XodrWriter::write(const OpenDriveMap& map, const std::string& file_path) {
    write_to_string(map);

    bool result = doc_.save_file(file_path.c_str(), indent_.c_str());

    if (!result) {
        error_message_ = "Failed to save XML to file";
        return false;
    }

    return true;
}

std::string XodrWriter::write_to_string(const OpenDriveMap& map) {
    doc_.reset();

    // 创建根节点
    pugi::xml_node root = doc_.append_child("OpenDRIVE");

    // 写入header
    write_header(root, map);

    // 写入道路
    for (size_t i = 0; i < map.num_roads(); ++i) {
        const auto* road = map.get_road(i);
        if (road) {
            write_road(root, *road);
        }
    }

    // 输出到字符串
    std::ostringstream oss;
    doc_.save(oss, indent_.c_str());
    return oss.str();
}

void XodrWriter::write_xml_declaration(pugi::xml_node node) {
    // pugixml会自动处理XML声明
    (void)node;
}

void XodrWriter::write_header(pugi::xml_node parent, const OpenDriveMap& map) {
    pugi::xml_node header = parent.append_child("header");

    // 解析版本号
    std::string version = map.version();
    int rev_major = 1;
    int rev_minor = 6;
    if (!version.empty()) {
        size_t dot_pos = version.find('.');
        if (dot_pos != std::string::npos) {
            try {
                rev_major = std::stoi(version.substr(0, dot_pos));
                rev_minor = std::stoi(version.substr(dot_pos + 1));
            } catch (...) {
                // 使用默认值
            }
        }
    }

    header.append_attribute("revMajor") = rev_major;
    header.append_attribute("revMinor") = rev_minor;

    if (!map.name().empty()) {
        header.append_attribute("name") = map.name().c_str();
    }

    header.append_attribute("version") = "1.00";

    // 生成日期
    std::time_t now = std::time(nullptr);
    std::tm* local_time = std::localtime(&now);
    char date_str[11];
    std::strftime(date_str, sizeof(date_str), "%Y-%m-%d", local_time);
    header.append_attribute("date") = date_str;

    header.append_attribute("north") = "0.0";
    header.append_attribute("south") = "0.0";
    header.append_attribute("east") = "0.0";
    header.append_attribute("west") = "0.0";

    // geoReference
    if (!map.geo_reference().empty()) {
        pugi::xml_node geo_ref = header.append_child("geoReference");
        geo_ref.text().set(map.geo_reference().c_str());
    }
}

void XodrWriter::write_road(pugi::xml_node parent, const Road& road) {
    pugi::xml_node road_node = parent.append_child("road");

    road_node.append_attribute("name") = road.name().c_str();
    road_node.append_attribute("length") = std::to_string(road.length()).c_str();
    road_node.append_attribute("id") = road.id().c_str();
    road_node.append_attribute("junction") = "-1";

    // link
    const auto& link = road.link();
    if (!link.predecessor_element_id().empty() || !link.successor_element_id().empty()) {
        pugi::xml_node link_node = road_node.append_child("link");

        if (!link.predecessor_element_id().empty()) {
            pugi::xml_node pred = link_node.append_child("predecessor");
            pred.append_attribute("elementId") = link.predecessor_element_id().c_str();
            if (link.predecessor_type() == RoadLink::ElementType::kRoad) {
                pred.append_attribute("elementType") = "road";
            } else {
                pred.append_attribute("elementType") = "junction";
            }
        }

        if (!link.successor_element_id().empty()) {
            pugi::xml_node succ = link_node.append_child("successor");
            succ.append_attribute("elementId") = link.successor_element_id().c_str();
            if (link.successor_type() == RoadLink::ElementType::kRoad) {
                succ.append_attribute("elementType") = "road";
            } else {
                succ.append_attribute("elementType") = "junction";
            }
        }
    }

    // planView
    write_plan_view(road_node, road);

    // lanes
    write_lanes(road_node, road);
}

void XodrWriter::write_plan_view(pugi::xml_node parent, const Road& road) {
    pugi::xml_node plan_view = parent.append_child("planView");

    const auto& plan_view_obj = road.plan_view();
    for (size_t i = 0; i < plan_view_obj.num_geometries(); ++i) {
        const auto* geom = plan_view_obj.get_geometry(i);
        if (geom) {
            write_geometry(plan_view, *geom);
        }
    }
}

void XodrWriter::write_geometry(pugi::xml_node parent, const Geometry& geometry) {
    pugi::xml_node geom_node = parent.append_child("geometry");

    geom_node.append_attribute("s") = std::to_string(geometry.s()).c_str();
    geom_node.append_attribute("x") = std::to_string(geometry.x()).c_str();
    geom_node.append_attribute("y") = std::to_string(geometry.y()).c_str();
    geom_node.append_attribute("hdg") = std::to_string(geometry.heading()).c_str();
    geom_node.append_attribute("length") = std::to_string(geometry.length()).c_str();

    switch (geometry.type()) {
        case GeometryType::kLine: {
            geom_node.append_child("line");
            break;
        }
        case GeometryType::kArc: {
            pugi::xml_node arc = geom_node.append_child("arc");
            arc.append_attribute("curvature") = std::to_string(geometry.get_curvature_at(0.0)).c_str();
            break;
        }
        case GeometryType::kSpiral: {
            pugi::xml_node spiral = geom_node.append_child("spiral");
            spiral.append_attribute("curvStart") = std::to_string(geometry.get_curvature_at(0.0)).c_str();
            spiral.append_attribute("curvEnd") = std::to_string(geometry.get_curvature_at(geometry.length())).c_str();
            break;
        }
        case GeometryType::kPoly3: {
            // 将Geometry转换为ParamPoly3以获取系数
            const ParamPoly3* poly3 = dynamic_cast<const ParamPoly3*>(&geometry);
            pugi::xml_node poly = geom_node.append_child("paramPoly3");
            if (poly3) {
                poly.append_attribute("aU") = std::to_string(poly3->aU()).c_str();
                poly.append_attribute("bU") = std::to_string(poly3->bU()).c_str();
                poly.append_attribute("cU") = std::to_string(poly3->cU()).c_str();
                poly.append_attribute("dU") = std::to_string(poly3->dU()).c_str();
                poly.append_attribute("aV") = std::to_string(poly3->aV()).c_str();
                poly.append_attribute("bV") = std::to_string(poly3->bV()).c_str();
                poly.append_attribute("cV") = std::to_string(poly3->cV()).c_str();
                poly.append_attribute("dV") = std::to_string(poly3->dV()).c_str();
                if (poly3->range() == Poly3Range::kNormalized) {
                    poly.append_attribute("pRange") = "normalized";
                } else {
                    poly.append_attribute("pRange") = "arcLength";
                }
            } else {
                // 备用：如果转换失败，写入默认值
                poly.append_attribute("aU") = "0.0";
                poly.append_attribute("bU") = "0.0";
                poly.append_attribute("cU") = "0.0";
                poly.append_attribute("dU") = "0.0";
                poly.append_attribute("aV") = "0.0";
                poly.append_attribute("bV") = "0.0";
                poly.append_attribute("cV") = "0.0";
                poly.append_attribute("dV") = "0.0";
                poly.append_attribute("pRange") = "arcLength";
            }
            break;
        }
    }
}

void XodrWriter::write_lanes(pugi::xml_node parent, const Road& road) {
    pugi::xml_node lanes = parent.append_child("lanes");

    for (size_t i = 0; i < road.num_lane_sections(); ++i) {
        const auto* section = road.get_lane_section(i);
        if (section) {
            write_lane_section(lanes, *section);
        }
    }
}

void XodrWriter::write_lane_section(pugi::xml_node parent, const LaneSection& section) {
    pugi::xml_node lane_section = parent.append_child("laneSection");

    lane_section.append_attribute("s") = std::to_string(section.s()).c_str();

    // center lane (lane id = 0)
    const auto* center_lane = section.get_lane(0);
    if (center_lane) {
        pugi::xml_node center = lane_section.append_child("center");
        write_lane(center, *center_lane);
    }

    // left lanes (negative ids)
    bool has_left = false;
    pugi::xml_node left;
    for (const auto& lane : section.lanes()) {
        if (lane->id() < 0) {
            if (!has_left) {
                left = lane_section.append_child("left");
                has_left = true;
            }
            write_lane(left, *lane);
        }
    }

    // right lanes (positive ids)
    bool has_right = false;
    pugi::xml_node right;
    for (const auto& lane : section.lanes()) {
        if (lane->id() > 0) {
            if (!has_right) {
                right = lane_section.append_child("right");
                has_right = true;
            }
            write_lane(right, *lane);
        }
    }
}

void XodrWriter::write_lane(pugi::xml_node parent, const Lane& lane) {
    pugi::xml_node lane_node = parent.append_child("lane");

    lane_node.append_attribute("id") = lane.id();

    // type
    std::string type_str = "none";
    switch (lane.type()) {
        case LaneType::kDriving: type_str = "driving"; break;
        case LaneType::kStop: type_str = "stop"; break;
        case LaneType::kShoulder: type_str = "shoulder"; break;
        case LaneType::kBiking: type_str = "biking"; break;
        case LaneType::kSidewalk: type_str = "sidewalk"; break;
        case LaneType::kBorder: type_str = "border"; break;
        case LaneType::kRestricted: type_str = "restricted"; break;
        case LaneType::kEntry: type_str = "entry"; break;
        case LaneType::kExit: type_str = "exit"; break;
        case LaneType::kOnRamp: type_str = "onRamp"; break;
        case LaneType::kOffRamp: type_str = "offRamp"; break;
        case LaneType::kConnect: type_str = "connect"; break;
        default: type_str = "none"; break;
    }
    lane_node.append_attribute("type") = type_str.c_str();
    lane_node.append_attribute("level") = "false";

    // width
    for (size_t i = 0; i < lane.num_widths(); ++i) {
        const auto* width = lane.get_width(i);
        if (width) {
            write_width(lane_node, *width);
        }
    }
}

void XodrWriter::write_width(pugi::xml_node parent, const LaneWidth& width) {
    pugi::xml_node width_node = parent.append_child("width");

    width_node.append_attribute("sOffset") = std::to_string(width.offset()).c_str();
    width_node.append_attribute("a") = std::to_string(width.a()).c_str();
    width_node.append_attribute("b") = std::to_string(width.b()).c_str();
    width_node.append_attribute("c") = std::to_string(width.c()).c_str();
    width_node.append_attribute("d") = std::to_string(width.d()).c_str();
}

}  // namespace map_base
