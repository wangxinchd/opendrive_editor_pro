# OpenDRIVE 地图编辑器 Phase 4: UI 功能 PRD

## 1. 概述

本文档描述 OpenDRIVE 地图编辑器的 UI 功能（Phase 4）的产品需求和技术实现细节。该阶段的目标是构建完整的图形用户界面，使用户能够直观地创建、编辑和查看 OpenDRIVE 地图。

## 2. 功能需求

### 2.1 主窗口

- **窗口标题**: "OpenDRIVE Map Editor"
- **最小尺寸**: 1024 x 768
- **支持**: 窗口最大化、最小化、关闭
- **菜单栏**: 文件、编辑、视图、工具、帮助
- **工具栏**: 常用操作快捷按钮
- **状态栏**: 显示当前状态和提示信息
- **鼠标位置显示**: 在状态栏区域显示当前鼠标在屏幕上的位置(x, y)以及对应的地图世界坐标位置

**主要函数调用说明：**

| 函数 | 说明 | 调用时机 |
|------|------|----------|
| `SetMapEditor(editor)` | 设置地图编辑器 | 初始化时由 ui_main.cpp 调用 |
| `OnNewMap()` | 新建地图 | 菜单/工具栏点击"新建"时 |
| `OnOpenFile()` | 打开文件 | 菜单/工具栏点击"打开"时 |
| `OnSaveFile()` | 保存文件 | 菜单/工具栏点击"保存"时 |
| `OnSaveFileAs()` | 另存为 | 菜单/工具栏点击"另存为"时 |
| `OnExportXodr()` | 导出XODR | 菜单点击"导出XODR"时 |
| `OnExportJson()` | 导出JSON | 菜单点击"导出JSON"时 |
| `OnUndo()` | 撤销 | 菜单/工具栏/快捷键 Ctrl+Z 时 |
| `OnRedo()` | 重做 | 菜单/工具栏/快捷键 Ctrl+Y 时 |
| `OnValidate()` | 验证地图 | 菜单点击"验证地图"时 |
| `OnZoomIn()` | 放大 | 菜单/工具栏/快捷键时 |
| `OnZoomOut()` | 缩小 | 菜单/工具栏/快捷键时 |
| `OnZoomFit()` | 适应窗口 | 菜单/工具栏/快捷键 Ctrl+0 时 |
| `OnResetView()` | 重置视图 | 菜单/工具栏/快捷键 Ctrl+R 时 |
| `OnRefresh()` | 刷新 | 菜单/快捷键 F5 时，手动刷新地图显示 |
| `OnSelectTool()` | 选择工具 | 工具栏/快捷键 V 时 |
| `OnPanTool()` | 平移工具 | 工具栏/快捷键 H 时 |
| `OnZoomTool()` | 缩放工具 | 工具栏/快捷键 Z 时 |
| `OnAddRoadTool()` | 添加道路工具 | 工具栏/快捷键 R 时 |
| `OnAddLaneTool()` | 添加车道工具 | 工具栏/快捷键 L 时 |
| `OnRoadCreated(road_id, name, length, x, y, heading)` | 道路创建槽函数 | RoadEditorDialog 发出 RoadCreated 信号时 |
| `OnLaneCreated(lane_id, type, a, b, c, d)` | 车道创建槽函数 | LaneEditorDialog 发出 LaneCreated 信号时 |
| `OnRoadTreeItemSelected(selection)` | 道路树选中槽函数 | 道路树发出 ItemSelected 信号时 |
| `OnMousePositionChanged(screen_pos, world_pos)` | 鼠标位置更新槽函数 | MapView 发出 MousePositionChanged 信号时 |
| `MapChanged()` | 地图已更改信号 | 地图数据变化时发出 |
| `SelectionChanged(selection)` | 选择已更改信号 | 选中元素变化时发出 |

### 2.2 道路树 (RoadTreeWidget)

- 显示地图中的道路结构
- 支持道路、车道段、车道三级层次
- 显示道路名称、类型信息
- 支持选择和双击编辑
- 支持上下文菜单

**主要函数调用说明：**

| 函数 | 说明 | 调用时机 |
|------|------|----------|
| `SetMapEditor(editor)` | 设置地图编辑器 | 初始化时由 MainWindow 调用 |
| `Refresh()` | 刷新树内容 | 地图数据变化时（道路添加/删除） |
| `ItemSelected(selection)` | 选中项目信号 | 用户点击道路/车道时发出 |
| `ItemDoubleClicked(selection)` | 双击项目信号 | 用户双击道路/车道时发出 |

### 2.3 属性面板 (PropertyPanel)

- 显示选中元素的属性
- 支持道路属性编辑（名称、长度等）
- 支持车道属性显示
- 支持车道段属性显示
- 应用更改功能

**主要函数调用说明：**

| 函数 | 说明 | 调用时机 |
|------|------|----------|
| `SetMapEditor(editor)` | 设置地图编辑器 | 初始化时由 MainWindow 调用 |
| `Refresh()` | 刷新属性显示 | 属性数据变化时 |
| `ShowSelectionProperties(selection)` | 显示选中元素属性 | 道路树或地图视图选中元素时 |
| `PropertyChanged()` | 属性已更改信号 | 用户修改属性并点击应用时发出 |
| `OnApplyChanges()` | 应用属性更改槽函数 | 点击"应用更改"按钮时调用 |

### 2.4 地图视图 (MapView)

- 绘制网格背景
- 绘制道路中心线
- 绘制车道
- 支持缩放（鼠标滚轮、按钮）
- 支持平移（鼠标拖拽）
- 适应窗口功能
- 重置视图功能

**主要函数调用说明：**

| 函数 | 说明 | 调用时机 |
|------|------|----------|
| `SetMapEditor(editor)` | 设置地图编辑器 | 初始化时由 MainWindow 调用 |
| `SetTool(tool)` | 设置当前编辑工具 | 工具栏选择工具时 |
| `Refresh()` | 刷新视图 | 地图数据变化时 |
| `ZoomIn()` | 放大视图 | 菜单/工具栏/鼠标滚轮放大时 |
| `ZoomOut()` | 缩小视图 | 菜单/工具栏/鼠标滚轮缩小时 |
| `ZoomFit()` | 适应窗口 | 菜单/工具栏/打开文件时 |
| `ResetView()` | 重置视图 | 菜单/工具栏重置时 |
| `OnMapChanged()` | 地图更改槽函数 | 收到 MapChanged 信号时 |
| `ElementSelected(selection)` | 元素选择信号 | 点击地图上的道路/车道时发出 |
| `MousePositionChanged(screen_pos, world_pos)` | 鼠标位置更新信号 | 鼠标在视图上移动时发出 |

### 2.5 道路编辑器对话框 (RoadEditorDialog)

- 创建新道路
- 设置道路ID（自动生成）
- 设置道路名称
- 设置道路长度
- 选择几何类型（直线、圆弧、螺旋线、ParamPoly3）

**主要函数调用说明：**

| 函数 | 说明 | 调用时机 |
|------|------|----------|
| `SetMode(mode)` | 设置编辑模式 | 打开对话框时（创建/编辑） |
| `SetRoad(road)` | 设置道路数据 | 编辑模式时填充表单 |
| `GetRoadId()` | 获取道路ID | 对话框确定时 |
| `GetRoadName()` | 获取道路名称 | 对话框确定时 |
| `GetRoadLength()` | 获取道路长度 | 对话框确定时 |
| `GetStartX()` | 获取起点X坐标 | 对话框确定时 |
| `GetStartY()` | 获取起点Y坐标 | 对话框确定时 |
| `GetStartHeading()` | 获取起点航向 | 对话框确定时 |
| `RoadCreated(road_id, name, length, x, y, heading)` | 道路创建信号 | 创建模式点击确定时发出 |
| `RoadUpdated(road_id, name)` | 道路更新信号 | 编辑模式点击确定时发出 |

### 2.6 车道编辑器对话框 (LaneEditorDialog)

- 创建新车道
- 设置车道ID
- 设置车道类型（driving, shoulder, stop, border, restricted, parking, none）

**主要函数调用说明：**

| 函数 | 说明 | 调用时机 |
|------|------|----------|
| `SetMode(mode)` | 设置编辑模式 | 打开对话框时（创建/编辑） |
| `SetLane(lane)` | 设置车道数据 | 编辑模式时填充表单 |
| `GetLaneId()` | 获取车道ID | 对话框确定时 |
| `GetLaneType()` | 获取车道类型 | 对话框确定时 |
| `GetWidthA()` | 获取宽度a系数 | 对话框确定时 |
| `GetWidthB()` | 获取宽度b系数 | 对话框确定时 |
| `GetWidthC()` | 获取宽度c系数 | 对话框确定时 |
| `GetWidthD()` | 获取宽度d系数 | 对话框确定时 |
| `LaneCreated(lane_id, type, a, b, c, d)` | 车道创建信号 | 创建模式点击确定时发出 |
| `LaneUpdated(lane_id, type, a, b, c, d)` | 车道更新信号 | 编辑模式点击确定时发出 |

### 2.7 设置对话框 (SettingsDialog)

- 提供编辑器外观和行为的自定义配置
- 通过菜单"视图" -> "设置"打开设置对话框
- 设置更改后自动应用到编辑器，无需重启

#### 2.7.1 显示设置

| 设置项 | 类型 | 默认值 | 说明 |
|--------|------|--------|------|
| 显示网格 | 布尔 | true | 控制地图视图中网格的显示 |
| 网格间距 | 浮点数 | 10.0 | 网格线之间的间距（米） |
| 网格颜色 | 颜色 | #CCCCCC | 网格线的颜色 |
| 显示道路中心线 | 布尔 | true | 控制道路中心线的显示 |
| 道路中心线颜色 | 颜色 | #FF0000 | 道路中心线的颜色 |
| 显示车道边界 | 布尔 | true | 控制车道边界的显示 |
| 车道边界颜色 | 颜色 | #0000FF | 车道边界的颜色 |
| 背景颜色 | 颜色 | #FFFFFF | 地图视图的背景颜色 |

#### 2.7.2 道路元素颜色设置

| 设置项 | 类型 | 默认值 | 说明 |
|--------|------|--------|------|
| 道路填充颜色 | 颜色 | #E0E0E0 | 道路区域的填充颜色 |
| 车道颜色（正向） | 颜色 | #808080 | 正向车道的默认颜色 |
| 车道颜色（逆向） | 颜色 | #A0A0A0 | 逆向车道的默认颜色 |
| 选中元素高亮颜色 | 颜色 | #FFFF00 | 选中道路/车道的强调颜色 |
| 交叉口颜色 | 颜色 | #90EE90 | 交叉口区域的颜色 |

#### 2.7.3 视图菜单配置

在"视图"菜单中添加以下选项：

```
视图
├── 放大 (Ctrl++)
├── 缩小 (Ctrl+-)
├── 适应窗口 (Ctrl+0)
├── 重置视图 (Ctrl+R)
├── ─────────────
├── 显示网格 (Ctrl+G)    [勾选]
├── 显示道路中心线        [勾选]
├── 显示车道边界          [勾选]
├── ─────────────
└── 设置...              (打开设置对话框)
```

**主要函数调用说明：**

| 函数 | 说明 | 调用时机 |
|------|------|----------|
| `OnOpenSettings()` | 打开设置对话框 | 菜单点击"设置"时 |
| `OnToggleGrid()` | 切换网格显示 | 菜单点击"显示网格"时 |
| `OnToggleCenterLine()` | 切换道路中心线显示 | 菜单点击"显示道路中心线"时 |
| `OnToggleLaneBoundary()` | 切换车道边界显示 | 菜单点击"显示车道边界"时 |
| `LoadSettings()` | 加载设置 | 程序启动时从配置文件加载 |
| `SaveSettings()` | 保存设置 | 设置更改时保存到配置文件 |

#### 2.7.4 配置文件

设置保存在用户配置目录的配置文件中（如 `~/.opendrive_editor/settings.ini`）：

```ini
[Display]
show_grid=true
grid_spacing=10.0
grid_color=#CCCCCC
show_center_line=true
center_line_color=#FF0000
show_lane_boundary=true
lane_boundary_color=#0000FF
background_color=#FFFFFF

[RoadElements]
road_fill_color=#E0E0E0
lane_color_forward=#808080
lane_color_reverse=#A0A0A0
selection_color=#FFFF00
junction_color=#90EE90
```

## 3. 技术架构

### 3.1 目录结构

```text
src/display/                          # Qt显示/UI库
├── CMakeLists.txt
├── main_window/                       # 主窗口模块
│   ├── main_window.h + .cpp + .ui
├── widgets/                          # 通用部件模块
│   ├── map_view.h + .cpp
│   ├── map_graphics_view.h + .cpp
│   ├── property_panel.h + .cpp
│   └── road_tree_widget.h + .cpp
└── dialogs/                          # 对话框模块
    ├── road_editor_dialog.h + .cpp + .ui
    └── lane_editor_dialog.h + .cpp + .ui
```

**说明：**
- UI文件(.ui)与对应的窗口代码放在一起
- 使用 `qt5_wrap_ui` 编译UI文件
- 模块化设计：main_window, widgets, dialogs 解耦

### 3.2 类设计

#### MainWindow

```cpp
class MainWindow : public QMainWindow {
public:
    explicit MainWindow(QWidget* parent = nullptr);
    void SetMapEditor(std::shared_ptr<editor::MapEditor> editor);

public slots:
    void OnNewMap();
    void OnOpenFile();
    void OnSaveFile();
    void OnSaveFileAs();
    void OnExportXodr();
    void OnExportJson();
    void OnExit();
    void OnUndo();
    void OnRedo();
    void OnValidate();
    void OnZoomIn();
    void OnZoomOut();
    void OnZoomFit();
    void OnResetView();
    void OnSelectTool();
    void OnPanTool();
    void OnZoomTool();
    void OnAddRoadTool();
    void OnAddLaneTool();
    void OnAbout();
    void OnDocumentation();
    void OnOpenSettings();
    void OnToggleGrid();
    void OnToggleCenterLine();
    void OnToggleLaneBoundary();

signals:
    void MapChanged();
    void SelectionChanged(const editor::Selection& selection);
    void StatusMessage(const QString& message);
    /**
     * @brief 鼠标位置更新信号
     * @param screen_pos 屏幕坐标
     * @param world_pos 世界坐标(地图坐标)
     */
    void MousePositionChanged(const QPoint& screen_pos, const map_base::Point2d& world_pos);

private:
    enum class ToolType { SELECT, PAN, ZOOM, ADD_ROAD, ADD_LANE };
    ToolType current_tool_ = ToolType::SELECT;
    std::shared_ptr<editor::MapEditor> map_editor_;
    QString current_file_path_;
    // UI components...
};
```

#### RoadTreeWidget

```cpp
class RoadTreeWidget : public QTreeWidget {
public:
    explicit RoadTreeWidget(QWidget* parent = nullptr);
    void SetMapEditor(std::shared_ptr<editor::MapEditor> editor);
    void Refresh();

signals:
    void ItemSelected(const editor::Selection& selection);
    void ItemDoubleClicked(const editor::Selection& selection);
};
```

#### PropertyPanel

```cpp
class PropertyPanel : public QWidget {
public:
    explicit PropertyPanel(QWidget* parent = nullptr);
    void SetMapEditor(std::shared_ptr<editor::MapEditor> editor);
    void Refresh();

public slots:
    void ShowSelectionProperties(const editor::Selection& selection);

private slots:
    void OnApplyChanges();
};
```

#### MapView

```cpp
enum class EditTool { SELECT, PAN, ZOOM, ADD_ROAD, ADD_LANE };

class MapView : public QWidget {
public:
    explicit MapView(QWidget* parent = nullptr);
    void SetMapEditor(std::shared_ptr<editor::MapEditor> editor);
    void SetTool(EditTool tool);
    void Refresh();
    void ZoomIn();
    void ZoomOut();
    void ZoomFit();
    void ResetView();

signals:
    void ElementSelected(const editor::Selection& selection);
    void MapChanged();

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
};
```

#### RoadEditorDialog

```cpp
class RoadEditorDialog : public QDialog {
public:
    explicit RoadEditorDialog(QWidget* parent = nullptr);
    QString GetRoadName() const;
    QString GetRoadId() const;
    double GetRoadLength() const;
    void SetRoadName(const QString& name);
    void SetRoadId(const QString& id);
    void SetRoadLength(double length);
};
```

#### LaneEditorDialog

```cpp
class LaneEditorDialog : public QDialog {
public:
    explicit LaneEditorDialog(QWidget* parent = nullptr);
    int GetLaneId() const;
    QString GetLaneType() const;
    void SetLaneId(int id);
    void SetLaneType(const QString& type);
};
```

#### SettingsDialog

```cpp
class SettingsDialog : public QDialog {
public:
    explicit SettingsDialog(QWidget* parent = nullptr);
    void LoadSettings();      // 从配置文件加载设置
    void SaveSettings();      // 保存设置到配置文件

signals:
    void SettingsChanged();   // 设置更改信号

// 显示设置
public slots:
    void OnShowGridToggled(bool checked);
    void OnGridSpacingChanged(double spacing);
    void OnGridColorChanged(const QColor& color);
    void OnShowCenterLineToggled(bool checked);
    void OnShowLaneBoundaryToggled(bool checked);

// 道路元素颜色设置
public slots:
    void OnRoadFillColorChanged(const QColor& color);
    void OnLaneColorForwardChanged(const QColor& color);
    void OnLaneColorReverseChanged(const QColor& color);
    void OnSelectionColorChanged(const QColor& color);
    void OnJunctionColorChanged(const QColor& color);

private:
    void InitUI();
    void ConnectSignals();
};
```

## 4. 菜单和工具栏设计

### 4.1 菜单栏

| 菜单 | 功能 |
|------|------|
| 文件 | 新建地图、打开、保存、另存为、导出XODR、导出JSON、退出 |
| 编辑 | 撤销、重做、验证地图 |
| 视图 | 放大、缩小、适应窗口、重置视图、显示网格、显示道路中心线、显示车道边界、设置 |
| 工具 | 选择工具、平移工具、缩放工具、添加道路、添加车道 |
| 帮助 | 关于、文档 |

### 4.2 工具栏

- 文件操作: 新建、打开、保存
- 编辑操作: 撤销、重做
- 工具: 选择、平移、缩放
- 添加: 添加道路、添加车道

### 4.3 快捷键

| 快捷键 | 功能 |
|--------|------|
| Ctrl+N | 新建地图 |
| Ctrl+O | 打开文件 |
| Ctrl+S | 保存 |
| Ctrl+Shift+S | 另存为 |
| Ctrl+Z | 撤销 |
| Ctrl+Y | 重做 |
| Ctrl+V | 验证地图 |
| Ctrl+0 | 适应窗口 |
| Ctrl+R | 重置视图 |
| F5 | 刷新地图 |
| V | 选择工具 |
| H | 平移工具 |
| Z | 缩放工具 |
| R | 添加道路 |
| L | 添加车道 |
| Ctrl+G | 切换显示网格 |
| Ctrl+, | 打开设置对话框 |

## 5. 实现细节

### 5.1 坐标系统

- OpenDRIVE 使用左手坐标系
- 屏幕显示使用右手坐标系（Y轴向下）
- 需要进行坐标转换

```cpp
QPoint MapView::WorldToScreen(const map_base::Point2d& world_pos) const {
    return QPoint(
        static_cast<int>(world_pos.x() * scale_ + offset_.x()),
        static_cast<int>(-world_pos.y() * scale_ + offset_.y())  // Y轴反转
    );
}
```

### 5.2 渲染流程

1. 绘制背景（白色）
2. 绘制网格
3. 绘制道路中心线
4. 绘制车道
5. 绘制选择高亮

### 5.3 交互处理

- **缩放**: 鼠标滚轮或菜单/工具栏按钮
- **平移**: 鼠标中键拖拽或选择平移工具后左键拖拽
- **选择**: 点击道路/车道元素

## 6. 测试策略

### 6.1 单元测试

- 测试各UI组件的创建和初始化
- 测试属性面板显示正确性
- 测试对话框输入验证

### 6.2 集成测试

- 测试主窗口与编辑器模块的集成
- 测试地图视图渲染正确性
- 测试文件操作（新建、打开、保存）

### 6.3 可执行文件

项目包含两个可执行文件：
- `opendrive_map_test`：地图数据模型测试程序
- `opendrive_editor_ui`：地图像编辑器主程序

## 7. 后续工作

- 完善地图视图的车道渲染
- 实现交互式几何编辑
- 添加更多编辑工具
- 完善验证规则
- 性能优化

## 8. 预计工时

| 任务 | 预计工时 |
|------|----------|
| 4.1 主窗口 + 道路树 | 3天 |
| 4.2 属性面板 | 2天 |
| 4.3 地图视图（渲染） | 4天 |
| 4.4 道路编辑器对话框 | 3天 |
| 4.5 车道编辑器对话框 | 3天 |
| 4.6 交叉口编辑器 | 2天 |

---

*文档版本: 1.0*
*创建日期: 2026-02-18*

