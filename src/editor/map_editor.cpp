#include "editor/map_editor.h"

#include <algorithm>

#include "map_base/open_drive_map.h"
#include "xodr_writer.h"
#include "xodr_validator.h"

namespace editor {

// ============ Selection ============

std::string Selection::to_string() const {
    std::string result;
    switch (type) {
        case SelectableType::ROAD:
            result = "Road:" + road_id;
            break;
        case SelectableType::LANE:
            result = "Road:" + road_id + "/Lane:" + std::to_string(lane_id);
            break;
        case SelectableType::LANE_SECTION:
            result = "Road:" + road_id + "/LaneSection:" + std::to_string(lane_section_index);
            break;
        case SelectableType::GEOMETRY:
            result = "Road:" + road_id + "/Geometry:" + std::to_string(geometry_index);
            break;
        case SelectableType::JUNCTION:
            result = "Junction:" + road_id;
            break;
        default:
            result = "Unknown";
            break;
    }
    return result;
}

// ============ MapEditor ============

MapEditor::MapEditor() = default;

void MapEditor::SetMap(std::shared_ptr<map_base::OpenDriveMap> map) {
    map_ = map;
    // 清除选择和撤销/重做栈
    ClearSelection();
    undo_stack_.clear();
    redo_stack_.clear();
}

std::shared_ptr<map_base::OpenDriveMap> MapEditor::GetMap() const {
    return map_;
}

void MapEditor::ExecuteOperation(EditOperationPtr operation) {
    if (!operation || !map_) return;

    // 执行操作
    operation->Execute(map_.get());

    // 将操作移到撤销栈
    undo_stack_.push_back(std::move(operation));

    // 清理重做栈
    ClearRedoStack();
}

void MapEditor::Undo() {
    if (!CanUndo() || !map_) return;

    // 获取最后一个操作
    EditOperationPtr operation = std::move(undo_stack_.back());
    undo_stack_.pop_back();

    // 撤销操作
    operation->Undo(map_.get());

    // 将操作移到重做栈
    redo_stack_.push_back(std::move(operation));
}

void MapEditor::Redo() {
    if (!CanRedo() || !map_) return;

    // 获取最后一个可重做的操作
    EditOperationPtr operation = std::move(redo_stack_.back());
    redo_stack_.pop_back();

    // 执行操作
    operation->Execute(map_.get());

    // 将操作移回撤销栈
    undo_stack_.push_back(std::move(operation));
}

std::string MapEditor::GetLastOperationDescription() const {
    if (!undo_stack_.empty()) {
        return undo_stack_.back()->GetDescription();
    }
    return "";
}

void MapEditor::ClearRedoStack() {
    redo_stack_.clear();
}

// ============ 选择管理 ============

void MapEditor::Select(const Selection& selection) {
    selection_.clear();
    selection_.push_back(selection);
}

void MapEditor::ClearSelection() {
    selection_.clear();
}

void MapEditor::AddToSelection(const Selection& selection) {
    if (!IsSelected(selection)) {
        selection_.push_back(selection);
    }
}

void MapEditor::RemoveFromSelection(const Selection& selection) {
    auto it = std::remove_if(selection_.begin(), selection_.end(),
        [&selection](const Selection& s) {
            return s.type == selection.type &&
                   s.road_id == selection.road_id &&
                   s.lane_section_index == selection.lane_section_index &&
                   s.lane_id == selection.lane_id;
        });
    selection_.erase(it, selection_.end());
}

bool MapEditor::IsSelected(const Selection& selection) const {
    return std::find_if(selection_.begin(), selection_.end(),
        [&selection](const Selection& s) {
            return s.type == selection.type &&
                   s.road_id == selection.road_id &&
                   s.lane_section_index == selection.lane_section_index &&
                   s.lane_id == selection.lane_id;
        }) != selection_.end();
}

// ============ 验证 ============

std::vector<map_base::ValidationError> MapEditor::Validate() const {
    if (!map_) {
        return {};
    }

    map_base::XodrValidator validator;
    return validator.validate(*map_);
}

// ============ 导入/导出 ============

bool MapEditor::ExportToXodr(const std::string& path) const {
    if (!map_) return false;

    map_base::XodrWriter writer;
    return writer.write(*map_, path);
}

bool MapEditor::ExportToJson(const std::string& path) const {
    // TODO: 实现JSON导出
    (void)path;
    return false;
}

// ============ 快捷方法 ============

void MapEditor::AddRoad(std::unique_ptr<map_base::Road> road) {
    auto operation = std::make_unique<AddRoadOperation>(std::move(road));
    ExecuteOperation(std::move(operation));
}

void MapEditor::DeleteRoad(const std::string& road_id) {
    auto operation = std::make_unique<DeleteRoadOperation>(road_id);
    ExecuteOperation(std::move(operation));
}

void MapEditor::AddGeometry(const std::string& road_id,
                           std::unique_ptr<map_base::Geometry> geometry) {
    auto operation = std::make_unique<AddGeometryOperation>(road_id, std::move(geometry));
    ExecuteOperation(std::move(operation));
}

void MapEditor::AddLaneSection(const std::string& road_id,
                              std::unique_ptr<map_base::LaneSection> lane_section) {
    auto operation = std::make_unique<AddLaneSectionOperation>(road_id, std::move(lane_section));
    ExecuteOperation(std::move(operation));
}

}  // namespace editor

