#pragma once

#include <memory>
#include <string>
#include <vector>

#include "editor/edit_operation.h"
#include "xodr_validator.h"

namespace map_base {
class OpenDriveMap;
}  // namespace map_base

namespace editor {

/**
 * @brief 可选择元素的类型
 */
enum class SelectableType {
    ROAD,
    LANE,
    JUNCTION,
    LANE_SECTION,
    OBJECT,
    SIGNAL,
    GEOMETRY
};

/**
 * @brief 选择项结构
 */
struct Selection {
    SelectableType type;
    std::string road_id;     // 道路ID
    int lane_section_index = -1;  // 车道段索引
    int lane_id = 0;          // 车道ID
    size_t geometry_index = 0;    // 几何元素索引

    std::string to_string() const;
};

/**
 * @brief 地图编辑器
 *
 * 负责地图的编辑操作，包含撤销/重做功能和选择管理。
 */
class MapEditor {
public:
    MapEditor();

    // ============ 地图操作 ============

    /**
     * @brief 设置地图
     * @param map 地图共享指针
     */
    void SetMap(std::shared_ptr<map_base::OpenDriveMap> map);

    /**
     * @brief 获取地图
     * @return 地图共享指针
     */
    std::shared_ptr<map_base::OpenDriveMap> GetMap() const;

    /**
     * @brief 检查是否有地图
     * @return 是否有地图
     */
    bool HasMap() const { return map_ != nullptr; }

    // ============ 编辑操作 ============

    /**
     * @brief 执行编辑操作
     * @param operation 编辑操作
     */
    void ExecuteOperation(EditOperationPtr operation);

    /**
     * @brief 撤销上一个操作
     */
    void Undo();

    /**
     * @brief 重做上一个撤销的操作
     */
    void Redo();

    /**
     * @brief 是否可以撤销
     * @return 是否可以撤销
     */
    bool CanUndo() const { return !undo_stack_.empty(); }

    /**
     * @brief 是否可以重做
     * @return 是否可以重做
     */
    bool CanRedo() const { return !redo_stack_.empty(); }

    /**
     * @brief 获取撤销栈大小
     * @return 撤销栈大小
     */
    size_t UndoStackSize() const { return undo_stack_.size(); }

    /**
     * @brief 获取重做栈大小
     * @return 重做栈大小
     */
    size_t RedoStackSize() const { return redo_stack_.size(); }

    /**
     * @brief 获取最后一个操作的描述
     * @return 操作描述，如果栈为空则返回空字符串
     */
    std::string GetLastOperationDescription() const;

    // ============ 选择管理 ============

    /**
     * @brief 选择元素
     * @param selection 选择项
     */
    void Select(const Selection& selection);

    /**
     * @brief 清除选择
     */
    void ClearSelection();

    /**
     * @brief 添加到选择集
     * @param selection 选择项
     */
    void AddToSelection(const Selection& selection);

    /**
     * @brief 从选择集移除
     * @param selection 选择项
     */
    void RemoveFromSelection(const Selection& selection);

    /**
     * @brief 获取当前选择
     * @return 选择列表
     */
    const std::vector<Selection>& GetSelection() const { return selection_; }

    /**
     * @brief 是否已选择
     * @return 是否有选择
     */
    bool HasSelection() const { return !selection_.empty(); }

    /**
     * @brief 检查是否已选择指定元素
     * @param selection 选择项
     * @return 是否已选择
     */
    bool IsSelected(const Selection& selection) const;

    // ============ 验证 ============

    /**
     * @brief 验证地图
     * @return 验证错误列表
     */
    std::vector<map_base::ValidationError> Validate() const;

    // ============ 导入/导出 ============

    /**
     * @brief 导出到XODR文件
     * @param path 文件路径
     * @return 是否成功
     */
    bool ExportToXodr(const std::string& path) const;

    /**
     * @brief 导出到JSON文件
     * @param path 文件路径
     * @return 是否成功
     */
    bool ExportToJson(const std::string& path) const;

    // ============ 修改地图（快捷方法） ============

    /**
     * @brief 添加道路
     * @param road 道路指针
     */
    void AddRoad(std::unique_ptr<map_base::Road> road);

    /**
     * @brief 删除道路
     * @param road_id 道路ID
     */
    void DeleteRoad(const std::string& road_id);

    /**
     * @brief 添加几何元素到道路
     * @param road_id 道路ID
     * @param geometry 几何元素
     */
    void AddGeometry(const std::string& road_id,
                    std::unique_ptr<map_base::Geometry> geometry);

    /**
     * @brief 添加车道段
     * @param road_id 道路ID
     * @param lane_section 车道段
     */
    void AddLaneSection(const std::string& road_id,
                       std::unique_ptr<map_base::LaneSection> lane_section);

private:
    /**
     * @brief 清理重做栈
     */
    void ClearRedoStack();

    std::shared_ptr<map_base::OpenDriveMap> map_;

    // 撤销/重做栈
    std::vector<EditOperationPtr> undo_stack_;
    std::vector<EditOperationPtr> redo_stack_;

    // 选择
    std::vector<Selection> selection_;
};

}  // namespace editor

