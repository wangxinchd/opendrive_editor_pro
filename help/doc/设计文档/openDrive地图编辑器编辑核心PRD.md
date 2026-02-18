# OpenDRIVE地图编辑器 - Phase 3: 编辑核心 PRD

## 1. 概述

本PRD描述OpenDRIVE地图编辑器Phase 3的实现目标：编辑核心功能。包括地图编辑器主类、编辑操作（Undo/Redo）、验证引擎和选择管理器。

## 2. 架构设计

### 2.1 模块划分

```text
editor/
├── edit_operation.h/cpp      # 编辑操作基类和具体实现
├── map_editor.h/cpp          # 地图编辑器主类
├── validation_engine.h/cpp   # 验证引擎
└── CMakeLists.txt            # 构建配置
```

### 2.2 依赖关系

```text
editor (依赖于 map_base)
├── map_base::OpenDriveMap    # 地图数据模型
├── map_base::Road            # 道路
├── map_base::Lane            # 车道
├── map_base::Geometry        # 几何元素
└── map_base::XodrValidator   # 基础验证器
```

## 3. 功能需求

### 3.1 MapEditor - 地图编辑器

**功能：**
- 管理地图数据
- 执行编辑操作（添加/删除/修改）
- 维护撤销/重做栈
- 管理选择状态
- 导出地图到XODR/JSON

**API：**

```cpp
class MapEditor {
public:
    // 地图操作
    void SetMap(std::shared_ptr<map_base::OpenDriveMap> map);
    std::shared_ptr<map_base::OpenDriveMap> GetMap() const;
    bool HasMap() const;

    // 编辑操作
    void ExecuteOperation(EditOperationPtr operation);
    void Undo();
    void Redo();
    bool CanUndo() const;
    bool CanRedo() const;
    size_t UndoStackSize() const;
    size_t RedoStackSize() const;
    std::string GetLastOperationDescription() const;

    // 选择管理
    void Select(const Selection& selection);
    void ClearSelection();
    void AddToSelection(const Selection& selection);
    void RemoveFromSelection(const Selection& selection);
    const std::vector<Selection>& GetSelection() const;
    bool HasSelection() const;
    bool IsSelected(const Selection& selection) const;

    // 验证
    std::vector<map_base::ValidationError> Validate() const;

    // 导出
    bool ExportToXodr(const std::string& path) const;
    bool ExportToJson(const std::string& path) const;

    // 快捷方法
    void AddRoad(std::unique_ptr<map_base::Road> road);
    void DeleteRoad(const std::string& road_id);
    void AddGeometry(const std::string& road_id, std::unique_ptr<map_base::Geometry> geometry);
    void AddLaneSection(const std::string& road_id, std::unique_ptr<map_base::LaneSection> lane_section);
};
```

### 3.2 EditOperation - 编辑操作

**功能：**
- 使用Command Pattern实现撤销/重做
- 提供操作基类和具体操作实现

**类层次：**

```cpp
class EditOperation {
public:
    virtual ~EditOperation() = default;
    virtual void Execute(OpenDriveMap* map) = 0;
    virtual void Undo(OpenDriveMap* map) = 0;
    virtual std::string GetDescription() const = 0;
};

// 具体操作实现
class AddRoadOperation : public EditOperation { ... };
class DeleteRoadOperation : public EditOperation { ... };
class ModifyRoadGeometryOperation : public EditOperation { ... };
class AddLaneSectionOperation : public EditOperation { ... };
class ModifyLaneWidthOperation : public EditOperation { ... };
class AddGeometryOperation : public EditOperation { ... };
```

### 3.3 Selection - 选择管理

**功能：**
- 支持多选
- 可选择不同类型的元素（道路、车道、车道段、几何元素、交叉口等）

**数据结构：**

```cpp
enum class SelectableType {
    ROAD, LANE, JUNCTION, LANE_SECTION, OBJECT, SIGNAL, GEOMETRY
};

struct Selection {
    SelectableType type;
    std::string road_id;
    int lane_section_index = -1;
    int lane_id = 0;
    size_t geometry_index = 0;
    std::string to_string() const;
};
```

### 3.4 ValidationEngine - 验证引擎

**功能：**
- 完整地图验证
- 道路验证
- 车道连接性验证
- 道路链接验证
- 道路连续性验证
- 交叉口验证

**API：**

```cpp
class ValidationEngine {
public:
    EditorValidationResult Validate(const map_base::OpenDriveMap& map);
    EditorValidationResult ValidateRoad(const map_base::Road& road);
    EditorValidationResult ValidateLaneConnectivity(const map_base::Road& road);
    EditorValidationResult ValidateJunction(const map_base::Junction& junction);
    EditorValidationResult ValidateGeometry(const map_base::PlanView& plan_view);
    EditorValidationResult ValidateRoadLinks(const map_base::OpenDriveMap& map);
    EditorValidationResult ValidateRoadContinuity(const map_base::OpenDriveMap& map);
    void SetStrictMode(bool strict);
    bool IsStrictMode() const;
};
```

**验证规则：**

| 规则代码 | 类型 | 描述 |
|---------|------|------|
| E101 | ERROR | 道路缺少ID |
| E102 | ERROR | 道路没有车道段 |
| E103 | ERROR | 道路长度必须为正 |
| E401 | ERROR | PlanView没有几何元素 |
| E402 | ERROR | 几何元素为空 |
| E403 | ERROR | 几何长度必须为正 |
| E404 | ERROR | 几何坐标无效 |
| W101 | WARNING | 道路没有名称 |
| W201 | WARNING | 车道段缺少中心车道 |
| W202 | WARNING | 车道没有宽度定义 |
| W401 | WARNING | 几何元素不连续 |
| W501 | WARNING | 前驱道路不存在 |
| W502 | WARNING | 后继道路不存在 |
| W601 | WARNING | 道路连接不连续 |
| W602 | WARNING | 道路连接航向不连续 |

## 4. 目录结构

```
opendrive_editor/
├── src/
│   ├── map_base/                    # 地图数据模型库
│   │   ├── geometry/
│   │   │   ├── geometry.h
│   │   │   ├── line.h + .cpp
│   │   │   ├── arc.h + .cpp
│   │   │   ├── spiral.h + .cpp
│   │   │   ├── param_poly3.h + .cpp
│   │   │   ├── plan_view.h + .cpp
│   │   │   ├── point2d.h + .cpp
│   │   │   └── pose2d.h + .cpp
│   │   ├── lane/
│   │   │   ├── lane.h + .cpp
│   │   │   ├── lane_section.h + .cpp
│   │   │   └── road.h + .cpp
│   │   ├── open_drive_map.h + .cpp
│   │   └── junction.h + .cpp
│   │
│   ├── map_io/                      # I/O库
│   │   ├── xodr_reader.h + .cpp
│   │   ├── xodr_writer.h + .cpp
│   │   └── xodr_validator.h + .cpp
│   │
│   └── editor/                      # 编辑器核心库
│       ├── CMakeLists.txt
│       ├── edit_operation.h + .cpp
│       ├── map_editor.h + .cpp
│       └── validation_engine.h + .cpp
│
└── CMakeLists.txt
```

## 5. 实现细节

### 5.1 撤销/重做机制

使用两个栈实现撤销/重做：
- `undo_stack_`: 存储已执行的操作
- `redo_stack_`: 存储已撤销的操作

执行新操作时清空redo栈。

### 5.2 选择管理

- 支持单一选择和多重选择
- Selection结构包含足够的信息来唯一定位任何可选择元素
- 提供`IsSelected()`方法快速检查元素是否被选择

### 5.3 验证引擎

验证引擎提供两种验证方式：
1. **完整验证**: 验证整个地图
2. **单项验证**: 只验证特定部分

验证结果包含错误、警告和信息三种级别。

## 6. 使用示例

```cpp
// 创建编辑器
editor::MapEditor map_editor;

// 创建并设置地图
auto map = std::make_shared<map_base::OpenDriveMap>();
map_editor.SetMap(map);

// 添加道路（自动记录到撤销栈）
auto road = std::make_unique<map_base::Road>("road_1");
road->plan_view().add_geometry(std::make_unique<map_base::Line>(0, 0, 0, 0, 100));
map_editor.AddRoad(std::move(road));

// 验证地图
auto errors = map_editor.Validate();
if (!errors.empty()) {
    // 处理验证错误
}

// 撤销
map_editor.Undo();

// 重做
map_editor.Redo();

// 选择道路
editor::Selection sel;
sel.type = editor::SelectableType::ROAD;
sel.road_id = "road_1";
map_editor.Select(sel);

// 导出
map_editor.ExportToXodr("output.xodr");
```

## 7. 测试结果

```text
=== Testing Editor Module ===
Map set to editor: yes
Road added, roads count: 1
Can undo: yes
Can redo: no
After undo, roads count: 1
Can undo: no
Can redo: yes
After redo, roads count: 1
Selection: yes
Selected: Road:road_editor_test
After clear, selection: no

=== Testing ValidationEngine ===
Validation errors: 0
Validation warnings: 0
Validation infos: 0

=== Editor Test Complete ===
```

## 8. 待完善

1. **EditOperation的完整实现**: 部分操作的Undo/Execute需要完善，以支持完整的数据恢复
2. **更多编辑操作**: 如修改道路名称、修改车道类型、删除车道等
3. **JSON导出**: ExportToJson方法需要实现
4. ** Junction验证**: 交叉口验证需要完善
5. **UI集成**: 与Qt界面集成（将在Phase 4实现）

## 9. 预计工时

| 任务 | 预计工时 |
|------|----------|
| 3.1 MapEditor + 撤销/重做 | 3天 |
| 3.2 EditOperation实现 | 3天 |
| 3.3 ValidationEngine | 2天 |
| 3.4 SelectionManager | 2天 |

---

**文档版本**: 1.0  
**创建日期**: 2026-02-18

