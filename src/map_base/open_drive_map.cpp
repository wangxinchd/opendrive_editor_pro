#include "map_base/open_drive_map.h"

#include <fstream>
#include <sstream>
#include <iomanip>
#include <cmath>

namespace map_base {

namespace {

std::string lane_type_to_string(LaneType type) {
    switch (type) {
        case LaneType::kNone: return "none";
        case LaneType::kDriving: return "driving";
        case LaneType::kStop: return "stop";
        case LaneType::kShoulder: return "shoulder";
        case LaneType::kBiking: return "biking";
        case LaneType::kSidewalk: return "sidewalk";
        case LaneType::kBorder: return "border";
        case LaneType::kRestricted: return "restricted";
        case LaneType::kEntry: return "entry";
        case LaneType::kExit: return "exit";
        case LaneType::kOnRamp: return "onRamp";
        case LaneType::kOffRamp: return "offRamp";
        case LaneType::kConnect: return "connect";
        default: return "unknown";
    }
}

}  // namespace

void OpenDriveMap::dump(const std::string& output_dir) const {
    // 生成文件名：地图名称.txt
    std::string file_name = name_.empty() ? "map" : name_;
    std::string file_path = output_dir + "/" + file_name + ".txt";

    std::ofstream file(file_path);
    if (!file.is_open()) {
        return;
    }

    file << "========================================\n";
    file << "OpenDRIVE Map Debug Dump\n";
    file << "========================================\n";
    file << "Map Name: " << (name_.empty() ? "(unnamed)" : name_) << "\n";
    file << "Version: " << version_ << "\n";
    file << "----------------------------------------\n\n";

    // 输出道路数量
    file << "Total Roads: " << num_roads() << "\n\n";

    // 遍历每个road
    for (size_t i = 0; i < num_roads(); ++i) {
        const Road* road = get_road(i);
        if (!road) continue;

        file << "----------------------------------------\n";
        file << "Road #" << (i + 1) << "\n";
        file << "----------------------------------------\n";
        file << "  ID: " << road->id() << "\n";
        file << "  Name: " << road->name() << "\n";
        file << "  Length: " << std::fixed << std::setprecision(2) << road->length() << " m\n";

        // 输出road参考线信息
        file << "\n  [Reference Line Info]\n";
        const PlanView& plan_view = road->plan_view();
        file << "    PlanView Length: " << std::fixed << std::setprecision(2) << plan_view.length() << " m\n";
        file << "    Number of Geometries: " << plan_view.num_geometries() << "\n";

        // 输出参考线的采样点（每1米采样一次）
        file << "    Reference Line Points (sampled every 1m):\n";
        double sample_interval = 1.0;
        double road_length = plan_view.length();
        for (double s = 0; s <= road_length; s += sample_interval) {
            Point2d pt = plan_view.get_point_at(s);
            double heading = plan_view.get_heading_at(s);
            double curvature = plan_view.get_curvature_at(s);
            file << "      s=" << std::setw(8) << std::fixed << std::setprecision(1) << s
                 << "  x=" << std::setw(12) << std::fixed << std::setprecision(3) << pt.x()
                 << "  y=" << std::setw(12) << std::fixed << std::setprecision(3) << pt.y()
                 << "  heading=" << std::setw(8) << std::fixed << std::setprecision(4) << heading << " rad"
                 << "  curvature=" << std::setw(10) << std::fixed << std::setprecision(6) << curvature << "\n";
        }

        // 输出每个lane的中心线点的信息
        file << "\n  [Lane Info]\n";
        file << "  Number of Lane Sections: " << road->num_lane_sections() << "\n";

        for (size_t sec_idx = 0; sec_idx < road->num_lane_sections(); ++sec_idx) {
            const LaneSection* lane_section = road->get_lane_section(sec_idx);
            if (!lane_section) continue;

            file << "\n    Lane Section #" << (sec_idx + 1) << "\n";
            file << "      s offset: " << std::fixed << std::setprecision(2) << lane_section->s() << " m\n";
            file << "      Number of Lanes: " << lane_section->num_lanes() << "\n";

            // 遍历每个lane
            const auto& lanes = lane_section->lanes();
            for (const auto& lane : lanes) {
                if (!lane) continue;

                file << "\n      Lane ID: " << lane->id() << "\n";
                file << "        Type: " << lane_type_to_string(lane->type()) << "\n";
                file << "        Widths: " << lane->num_widths() << "\n";

                // 输出车道中心线的采样点
                // 车道中心线 = 参考线 + 车道偏移
                double section_start_s = lane_section->s();
                double section_end_s = (sec_idx + 1 < road->num_lane_sections())
                    ? road->get_lane_section(sec_idx + 1)->s()
                    : road->length();

                file << "        Center Line Points (sampled every 1m):\n";
                for (double s = section_start_s; s <= section_end_s; s += sample_interval) {
                    // 获取参考线上的点
                    Point2d ref_pt = plan_view.get_point_at(s);
                    double ref_heading = plan_view.get_heading_at(s);

                    // 计算车道偏移（简单处理：假设车道宽度恒定）
                    double lane_offset = 0.0;
                    double lane_width = 0.0;
                    if (lane->num_widths() > 0) {
                        double s_in_section = s - section_start_s;
                        lane_width = lane->get_width_at(s_in_section);
                        lane_offset = lane_width * 0.5;  // 中心线偏移
                    }

                    // 计算车道中心线坐标
                    double lane_x = ref_pt.x() - lane_offset * std::sin(ref_heading);
                    double lane_y = ref_pt.y() + lane_offset * std::cos(ref_heading);

                    // 计算左右边界点
                    // 车道方向：正向车道(ID>0)沿参考线方向，逆向车道(ID<0)与参考线方向相反
                    double direction = (lane->id() > 0) ? 1.0 : -1.0;
                    
                    // 左边界点（相对于行驶方向）
                    double left_x = lane_x - (lane_width * 0.5) * direction * std::sin(ref_heading);
                    double left_y = lane_y + (lane_width * 0.5) * direction * std::cos(ref_heading);
                    
                    // 右边界点
                    double right_x = lane_x + (lane_width * 0.5) * direction * std::sin(ref_heading);
                    double right_y = lane_y - (lane_width * 0.5) * direction * std::cos(ref_heading);

                    file << std::left << "          s=" << std::setw(3) << std::fixed
                         << std::setprecision(2) << s << "  center=(" << std::setw(10) << std::fixed
                         << std::setprecision(6) << lane_x << "," << std::setw(10) << std::fixed
                         << std::setprecision(6) << lane_y << ")"
                         << "  left=(" << std::setw(10) << std::fixed << std::setprecision(6)
                         << left_x << "," << std::setw(10) << std::fixed << std::setprecision(6)
                         << left_y << ")"
                         << "  right=(" << std::setw(10) << std::fixed << std::setprecision(6)
                         << right_x << "," << std::setw(10) << std::fixed << std::setprecision(6)
                         << right_y << ")"
                         << "  lane_width=" << std::fixed << std::setprecision(6) << lane_width << "\n ";
                }
            }
        }

        file << "\n";
    }

    file << "========================================\n";
    file << "End of Dump\n";
    file << "========================================\n";

    file.close();
}

void OpenDriveMap::add_road(RoadPtr road) {
    if (road) {
        roads_.push_back(std::move(road));
    }
}

RoadPtr OpenDriveMap::remove_road(size_t index) {
    if (index >= roads_.size()) {
        return nullptr;
    }
    RoadPtr removed = std::move(roads_[index]);
    roads_.erase(roads_.begin() + index);
    return removed;
}

RoadPtr OpenDriveMap::remove_road(const std::string& road_id) {
    for (size_t i = 0; i < roads_.size(); ++i) {
        if (roads_[i]->id() == road_id) {
            RoadPtr removed = std::move(roads_[i]);
            roads_.erase(roads_.begin() + i);
            return removed;
        }
    }
    return nullptr;
}

const Road* OpenDriveMap::get_road(const std::string& id) const {
    for (const auto& road : roads_) {
        if (road->id() == id) {
            return road.get();
        }
    }
    return nullptr;
}

Road* OpenDriveMap::get_road(const std::string& id) {
    for (auto& road : roads_) {
        if (road->id() == id) {
            return road.get();
        }
    }
    return nullptr;
}

const Road* OpenDriveMap::get_road(size_t index) const {
    if (index >= roads_.size()) {
        return nullptr;
    }
    return roads_[index].get();
}

Road* OpenDriveMap::get_road(size_t index) {
    if (index >= roads_.size()) {
        return nullptr;
    }
    return roads_[index].get();
}

void OpenDriveMap::clear() {
    roads_.clear();
}

std::unique_ptr<OpenDriveMap> OpenDriveMap::clone() const {
    auto map = std::make_unique<OpenDriveMap>();
    map->set_name(name_);
    map->set_version(version_);
    map->set_geo_reference(geo_reference_);

    for (const auto& road : roads_) {
        map->add_road(road->clone());
    }

    return map;
}

}  // namespace map_base

