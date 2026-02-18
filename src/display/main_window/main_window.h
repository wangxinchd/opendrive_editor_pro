#pragma once

#include <memory>
#include <string>

#include <QMainWindow>
#include <QMenuBar>
#include <QToolBar>
#include <QStatusBar>
#include <QAction>
#include <QActionGroup>
#include <QLabel>

#include "editor/map_editor.h"
#include "map_base/geometry/point2d.h"

class QTreeWidget;
class QTreeWidgetItem;
class QWidget;

namespace display {

class RoadTreeWidget;
class PropertyPanel;
class MapView;
class RoadEditorDialog;
class LaneEditorDialog;
class SettingsDialog;

/**
 * @brief 主窗口类
 *
 * 应用程序主窗口，包含菜单栏、工具栏、道路树、地图视图和属性面板
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父窗口
     */
    explicit MainWindow(QWidget* parent = nullptr);

    /**
     * @brief 析构函数
     */
    ~MainWindow();

    /**
     * @brief 设置地图编辑器
     * @param editor 地图编辑器指针
     */
    void SetMapEditor(std::shared_ptr<editor::MapEditor> editor);

signals:
    /**
     * @brief 地图已更改信号
     */
    void MapChanged();

    /**
     * @brief 选择已更改信号
     */
    void SelectionChanged(const editor::Selection& selection);

    /**
     * @brief 状态栏消息信号
     */
    void StatusMessage(const QString& message);

public slots:
    // 文件操作
    void OnNewMap();
    void OnOpenFile();
    void OnSaveFile();
    void OnSaveFileAs();
    void OnExportXodr();
    void OnExportJson();
    void OnExit();

    // 编辑操作
    void OnUndo();
    void OnRedo();
    void OnValidate();

    // 视图操作
    void OnZoomIn();
    void OnZoomOut();
    void OnZoomFit();
    void OnResetView();
    void OnRefresh();

    // 工具操作
    void OnSelectTool();
    void OnPanTool();
    void OnZoomTool();
    void OnAddRoadTool();
    void OnAddLaneTool();

    // 帮助
    void OnAbout();
    void OnDocumentation();

    // 设置
    void OnOpenSettings();
    void OnToggleGrid();
    void OnToggleCenterLine();
    void OnToggleLaneBoundary();

    /**
     * @brief 鼠标位置更新槽函数
     * @param screen_pos 屏幕坐标
     * @param world_pos 世界坐标
     */
    void OnMousePositionChanged(const QPoint& screen_pos, const map_base::Point2d& world_pos);

    /**
     * @brief 道路创建槽函数
     * @param road_id 道路ID
     * @param name 名称
     * @param length 长度
     * @param x 起点X
     * @param y 起点Y
     * @param heading 起点航向
     */
    void OnRoadCreated(const QString& road_id, const QString& name,
                      double length, double x, double y, double heading);

    /**
     * @brief 车道创建槽函数
     * @param lane_id 车道ID
     * @param type 车道类型
     * @param a a系数
     * @param b b系数
     * @param c c系数
     * @param d d系数
     */
    void OnLaneCreated(int lane_id, const QString& type,
                      double a, double b, double c, double d);

protected:
    /**
     * @brief 关闭事件
     * @param event 关闭事件
     */
    void closeEvent(QCloseEvent* event) override;

    /**
     * @brief 初始化UI
     */
    void InitUI();

    /**
     * @brief 初始化菜单栏
     */
    void InitMenuBar();

    /**
     * @brief 初始化工具栏
     */
    void InitToolBar();

    /**
     * @brief 初始化状态栏
     */
    void InitStatusBar();

    /**
     * @brief 创建中心部件
     */
    void CreateCentralWidget();

    /**
     * @brief 更新UI状态
     */
    void UpdateUIState();

    /**
     * @brief 更新道路树
     */
    void UpdateRoadTree();

    /**
     * @brief 道路树项目选择槽函数
     * @param selection 选择信息
     */
    void OnRoadTreeItemSelected(const editor::Selection& selection);

    /**
     * @brief 更新 MapEditor 地址显示
     */
    void UpdateMapEditorAddressLabel();

private:
    std::shared_ptr<editor::MapEditor> map_editor_;

    // UI组件
    QWidget* central_widget_ = nullptr;

    // 实际组件
    RoadTreeWidget* road_tree_widget_ = nullptr;
    MapView* map_view_ = nullptr;
    PropertyPanel* property_panel_ = nullptr;

    // 菜单
    QMenu* file_menu_ = nullptr;
    QMenu* edit_menu_ = nullptr;
    QMenu* view_menu_ = nullptr;
    QMenu* tools_menu_ = nullptr;
    QMenu* help_menu_ = nullptr;

    // 工具栏
    QToolBar* main_toolbar_ = nullptr;

    // 动作
    QAction* action_new_ = nullptr;
    QAction* action_open_ = nullptr;
    QAction* action_save_ = nullptr;
    QAction* action_save_as_ = nullptr;
    QAction* action_export_xodr_ = nullptr;
    QAction* action_export_json_ = nullptr;
    QAction* action_exit_ = nullptr;

    QAction* action_undo_ = nullptr;
    QAction* action_redo_ = nullptr;
    QAction* action_validate_ = nullptr;

    QAction* action_select_ = nullptr;
    QAction* action_pan_ = nullptr;
    QAction* action_zoom_ = nullptr;
    QAction* action_add_road_ = nullptr;
    QAction* action_add_lane_ = nullptr;

    QAction* action_zoom_in_ = nullptr;
    QAction* action_zoom_out_ = nullptr;
    QAction* action_zoom_fit_ = nullptr;
    QAction* action_reset_view_ = nullptr;
    QAction* action_show_grid_ = nullptr;
    QAction* action_show_center_line_ = nullptr;
    QAction* action_show_lane_boundary_ = nullptr;
    QAction* action_settings_ = nullptr;

    // 当前工具
    enum class ToolType {
        SELECT,
        PAN,
        ZOOM,
        ADD_ROAD,
        ADD_LANE
    };
    ToolType current_tool_ = ToolType::SELECT;

    // 文件路径
    QString current_file_path_;

    // 状态栏
    QLabel* mouse_position_label_ = nullptr;
    QLabel* map_editor_address_label_ = nullptr;

    // 对话框
    RoadEditorDialog* road_editor_dialog_ = nullptr;
    LaneEditorDialog* lane_editor_dialog_ = nullptr;
    SettingsDialog* settings_dialog_ = nullptr;
};

}  // namespace display
