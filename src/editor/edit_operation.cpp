#include "editor/edit_operation.h"

#include <iostream>

#include "map_base/open_drive_map.h"
#include "map_base/lane/road.h"
#include "map_base/geometry/plan_view.h"
#include "map_base/lane/lane_section.h"

namespace editor {

// ============ AddRoadOperation ============

AddRoadOperation::AddRoadOperation(std::unique_ptr<map_base::Road> road)
    : road_(std::move(road)), removed_index_(-1) {}

void AddRoadOperation::Execute(map_base::OpenDriveMap* map) {
    if (map && road_) {
        // 保存道路的克隆以便撤销
        road_for_undo_ = road_->clone();
        // 添加道路到地图
        map->add_road(std::move(road_));
    }
}

void AddRoadOperation::Undo(map_base::OpenDriveMap* map) {
    if (map && road_for_undo_) {
        // 找到并移除刚添加的道路
        std::string road_id = road_for_undo_->id();
        for (size_t i = 0; i < map->num_roads(); ++i) {
            const auto* road = map->get_road(i);
            if (road && road->id() == road_id) {
                removed_index_ = static_cast<int>(i);
                // 从地图中移除道路（保存到road_以便重做）
                road_ = map->remove_road(i);
                break;
            }
        }
    }
}

std::string AddRoadOperation::GetDescription() const {
    return "Add Road: " + (road_for_undo_ ? road_for_undo_->id() : (road_ ? road_->id() : "unknown"));
}

// ============ DeleteRoadOperation ============

DeleteRoadOperation::DeleteRoadOperation(const std::string& road_id)
    : road_id_(road_id), removed_index_(-1) {}

void DeleteRoadOperation::Execute(map_base::OpenDriveMap* map) {
    if (!map) return;

    // 找到并保存要删除的道路
    for (size_t i = 0; i < map->num_roads(); ++i) {
        const auto* road = map->get_road(i);
        if (road && road->id() == road_id_) {
            removed_index_ = static_cast<int>(i);
            // 克隆道路数据以便撤销
            removed_road_ = road->clone();
            // 从地图中删除道路
            map->remove_road(i);
            break;
        }
    }
}

void DeleteRoadOperation::Undo(map_base::OpenDriveMap* map) {
    if (!map || !removed_road_) return;

    // 恢复道路到原来的位置
    if (removed_index_ >= 0 && static_cast<size_t>(removed_index_) <= map->num_roads()) {
        map->roads().insert(map->roads().begin() + removed_index_, std::move(removed_road_));
    } else {
        map->add_road(std::move(removed_road_));
    }
}

std::string DeleteRoadOperation::GetDescription() const {
    return "Delete Road: " + road_id_;
}

// ============ ModifyRoadGeometryOperation ============

ModifyRoadGeometryOperation::ModifyRoadGeometryOperation(
    const std::string& road_id,
    std::unique_ptr<map_base::PlanView> new_plan_view)
    : road_id_(road_id),
      new_plan_view_(std::move(new_plan_view)) {}

void ModifyRoadGeometryOperation::Execute(map_base::OpenDriveMap* map) {
    if (!map || !new_plan_view_) return;

    for (size_t i = 0; i < map->num_roads(); ++i) {
        auto* road = const_cast<map_base::Road*>(map->get_road(i));
        if (road && road->id() == road_id_) {
            // 保存旧的PlanView
            // 注意：需要实现PlanView的clone
            // 这里简化处理
            break;
        }
    }
    // 实际修改操作需要Road提供set_plan_view方法
    (void)road_id_;
}

void ModifyRoadGeometryOperation::Undo(map_base::OpenDriveMap* map) {
    // 撤销修改，恢复旧的PlanView
    (void)map;
}

std::string ModifyRoadGeometryOperation::GetDescription() const {
    return "Modify Road Geometry: " + road_id_;
}

// ============ AddLaneSectionOperation ============

AddLaneSectionOperation::AddLaneSectionOperation(
    const std::string& road_id,
    std::unique_ptr<map_base::LaneSection> lane_section)
    : road_id_(road_id),
      lane_section_(std::move(lane_section)),
      added_index_(-1) {}

void AddLaneSectionOperation::Execute(map_base::OpenDriveMap* map) {
    if (!map || !lane_section_) return;

    for (size_t i = 0; i < map->num_roads(); ++i) {
        auto* road = const_cast<map_base::Road*>(map->get_road(i));
        if (road && road->id() == road_id_) {
            // 保存车道段的克隆用于撤销
            lane_section_for_undo_ = lane_section_->clone();
            added_index_ = road->num_lane_sections();
            road->add_lane_section(std::move(lane_section_));
            break;
        }
    }
}

void AddLaneSectionOperation::Undo(map_base::OpenDriveMap* map) {
    if (!map || added_index_ < 0) return;

    for (size_t i = 0; i < map->num_roads(); ++i) {
        auto* road = const_cast<map_base::Road*>(map->get_road(i));
        if (road && road->id() == road_id_) {
            // 移除刚添加的车道段
            auto removed = road->remove_lane_section(added_index_);
            if (removed) {
                lane_section_ = std::move(removed);
            }
            break;
        }
    }
}

std::string AddLaneSectionOperation::GetDescription() const {
    return "Add Lane Section to Road: " + road_id_;
}

// ============ ModifyLaneWidthOperation ============

ModifyLaneWidthOperation::ModifyLaneWidthOperation(
    const std::string& road_id, int lane_section_index, int lane_id,
    size_t width_index, double new_a, double new_b, double new_c, double new_d)
    : road_id_(road_id),
      lane_section_index_(lane_section_index),
      lane_id_(lane_id),
      width_index_(width_index),
      new_a_(new_a), new_b_(new_b), new_c_(new_c), new_d_(new_d) {}

void ModifyLaneWidthOperation::Execute(map_base::OpenDriveMap* map) {
    if (!map) return;

    for (size_t i = 0; i < map->num_roads(); ++i) {
        auto* road = const_cast<map_base::Road*>(map->get_road(i));
        if (road && road->id() == road_id_) {
            auto* section = const_cast<map_base::LaneSection*>(
                road->get_lane_section(lane_section_index_));
            if (section) {
                auto* lane = const_cast<map_base::Lane*>(section->get_lane(lane_id_));
                if (lane && width_index_ < lane->num_widths()) {
                    auto* width = const_cast<map_base::LaneWidth*>(lane->get_width(width_index_));
                    if (width) {
                        // 保存旧值
                        // width->set_a(new_a_); // 需要实现setter
                        // width->set_b(new_b_);
                        // width->set_c(new_c_);
                        // width->set_d(new_d_);
                        (void)width;
                    }
                }
            }
            break;
        }
    }
}

void ModifyLaneWidthOperation::Undo(map_base::OpenDriveMap* map) {
    // 撤销修改，恢复旧值
    (void)map;
}

std::string ModifyLaneWidthOperation::GetDescription() const {
    return "Modify Lane Width: Road " + road_id_ +
           ", Lane " + std::to_string(lane_id_);
}

// ============ AddGeometryOperation ============

AddGeometryOperation::AddGeometryOperation(
    const std::string& road_id,
    std::unique_ptr<map_base::Geometry> geometry)
    : road_id_(road_id),
      geometry_(std::move(geometry)) {}

void AddGeometryOperation::Execute(map_base::OpenDriveMap* map) {
    if (!map || !geometry_) return;

    for (size_t i = 0; i < map->num_roads(); ++i) {
        auto* road = const_cast<map_base::Road*>(map->get_road(i));
        if (road && road->id() == road_id_) {
            road->plan_view().add_geometry(std::move(geometry_));
            break;
        }
    }
}

void AddGeometryOperation::Undo(map_base::OpenDriveMap* map) {
    // 撤销添加，移除刚添加的几何元素
    (void)map;
}

std::string AddGeometryOperation::GetDescription() const {
    return "Add Geometry to Road: " + road_id_;
}

}  // namespace editor










