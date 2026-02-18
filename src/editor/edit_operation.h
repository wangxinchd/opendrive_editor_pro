#pragma once

#include <memory>
#include <string>

#include "map_base/geometry/geometry.h"
#include "map_base/open_drive_map.h"
#include "map_base/lane/road.h"
#include "map_base/geometry/plan_view.h"
#include "map_base/lane/lane_section.h"

namespace editor {

/**
 * @brief 编辑操作基类
 *
 * 所有编辑操作都继承此类，实现 Execute() 和 Undo() 方法。
 * 使用 Command Pattern 实现撤销/重做功能。
 */
class EditOperation {
public:
    virtual ~EditOperation() = default;

    /**
     * @brief 执行操作
     * @param map 地图对象指针
     */
    virtual void Execute(map_base::OpenDriveMap* map) = 0;

    /**
     * @brief 撤销操作
     * @param map 地图对象指针
     */
    virtual void Undo(map_base::OpenDriveMap* map) = 0;

    /**
     * @brief 获取操作描述
     * @return 操作描述字符串
     */
    virtual std::string GetDescription() const = 0;
};

using EditOperationPtr = std::unique_ptr<EditOperation>;

// ============ 具体操作实现 ============

/**
 * @brief 添加道路操作
 */
class AddRoadOperation : public EditOperation {
public:
    explicit AddRoadOperation(std::unique_ptr<map_base::Road> road);

    void Execute(map_base::OpenDriveMap* map) override;
    void Undo(map_base::OpenDriveMap* map) override;
    std::string GetDescription() const override;

private:
    std::unique_ptr<map_base::Road> road_;          // 用于重做
    std::unique_ptr<map_base::Road> road_for_undo_; // 用于撤销
    int removed_index_ = -1;  // 记录删除时的位置
};

/**
 * @brief 删除道路操作
 */
class DeleteRoadOperation : public EditOperation {
public:
    explicit DeleteRoadOperation(const std::string& road_id);

    void Execute(map_base::OpenDriveMap* map) override;
    void Undo(map_base::OpenDriveMap* map) override;
    std::string GetDescription() const override;

private:
    std::string road_id_;
    std::unique_ptr<map_base::Road> removed_road_;
    int removed_index_ = -1;
};

/**
 * @brief 修改道路几何操作
 */
class ModifyRoadGeometryOperation : public EditOperation {
public:
    ModifyRoadGeometryOperation(const std::string& road_id,
                                std::unique_ptr<map_base::PlanView> new_plan_view);

    void Execute(map_base::OpenDriveMap* map) override;
    void Undo(map_base::OpenDriveMap* map) override;
    std::string GetDescription() const override;

private:
    std::string road_id_;
    std::unique_ptr<map_base::PlanView> new_plan_view_;
    std::unique_ptr<map_base::PlanView> old_plan_view_;
};

/**
 * @brief 添加车道段操作
 */
class AddLaneSectionOperation : public EditOperation {
public:
    AddLaneSectionOperation(const std::string& road_id,
                            std::unique_ptr<map_base::LaneSection> lane_section);

    void Execute(map_base::OpenDriveMap* map) override;
    void Undo(map_base::OpenDriveMap* map) override;
    std::string GetDescription() const override;

private:
    std::string road_id_;
    std::unique_ptr<map_base::LaneSection> lane_section_;          // 用于重做
    std::unique_ptr<map_base::LaneSection> lane_section_for_undo_; // 用于撤销
    int added_index_ = -1;  // 记录添加时的索引位置
};

/**
 * @brief 修改车道宽度操作
 */
class ModifyLaneWidthOperation : public EditOperation {
public:
    ModifyLaneWidthOperation(const std::string& road_id, int lane_section_index,
                             int lane_id, size_t width_index,
                             double new_a, double new_b, double new_c, double new_d);

    void Execute(map_base::OpenDriveMap* map) override;
    void Undo(map_base::OpenDriveMap* map) override;
    std::string GetDescription() const override;

private:
    std::string road_id_;
    int lane_section_index_;
    int lane_id_;
    size_t width_index_;
    double new_a_, new_b_, new_c_, new_d_;
    double old_a_, old_b_, old_c_, old_d_;
};

/**
 * @brief 添加几何元素操作
 */
class AddGeometryOperation : public EditOperation {
public:
    AddGeometryOperation(const std::string& road_id,
                        std::unique_ptr<map_base::Geometry> geometry);

    void Execute(map_base::OpenDriveMap* map) override;
    void Undo(map_base::OpenDriveMap* map) override;
    std::string GetDescription() const override;

private:
    std::string road_id_;
    std::unique_ptr<map_base::Geometry> geometry_;
};

}  // namespace editor

