#include "main_window.h"

#include <iostream>

#include <QAction>
#include <QMenuBar>
#include <QToolBar>
#include <QStatusBar>
#include <QMessageBox>
#include <QFileDialog>
#include <QCloseEvent>
#include <QSplitter>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QDebug>

#include "widgets/road_tree_widget.h"
#include "widgets/property_panel.h"
#include "widgets/map_view.h"
#include "dialogs/road_editor_dialog.h"
#include "dialogs/lane_editor_dialog.h"
#include "dialogs/settings_dialog.h"
#include "settings/map_settings.h"

#include "map_base/open_drive_map.h"
#include "map_base/lane/road.h"
#include "map_base/geometry/line.h"
#include "map_base/lane/lane_section.h"
#include "map_base/lane/lane.h"
#include "map_io/xodr_reader.h"

namespace display {

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent) {
    setWindowTitle("OpenDRIVE Map Editor");
    setMinimumSize(1024, 768);

    InitUI();
}

MainWindow::~MainWindow() = default;

void MainWindow::SetMapEditor(std::shared_ptr<editor::MapEditor> editor) {
    map_editor_ = editor;
    if (map_view_) {
        map_view_->SetMapEditor(editor);
    }
    if (road_tree_widget_) {
        road_tree_widget_->SetMapEditor(editor);
    }
    // 更新状态栏显示的地址
    UpdateMapEditorAddressLabel();
    UpdateUIState();
    UpdateRoadTree();
    emit MapChanged();
}

void MainWindow::InitUI() {
    InitMenuBar();
    InitToolBar();
    InitStatusBar();
    CreateCentralWidget();
    UpdateUIState();
}

void MainWindow::InitMenuBar() {
    // 文件菜单
    file_menu_ = menuBar()->addMenu(tr("文件(&F)"));

    action_new_ = new QAction(tr("新建地图"), this);
    action_new_->setShortcut(QKeySequence::New);
    action_new_->setStatusTip(tr("创建新地图"));
    connect(action_new_, &QAction::triggered, this, &MainWindow::OnNewMap);
    file_menu_->addAction(action_new_);

    action_open_ = new QAction(tr("打开..."), this);
    action_open_->setShortcut(QKeySequence::Open);
    action_open_->setStatusTip(tr("打开XODR文件"));
    connect(action_open_, &QAction::triggered, this, &MainWindow::OnOpenFile);
    file_menu_->addAction(action_open_);

    file_menu_->addSeparator();

    action_save_ = new QAction(tr("保存"), this);
    action_save_->setShortcut(QKeySequence::Save);
    action_save_->setStatusTip(tr("保存到当前文件"));
    connect(action_save_, &QAction::triggered, this, &MainWindow::OnSaveFile);
    file_menu_->addAction(action_save_);

    action_save_as_ = new QAction(tr("另存为..."), this);
    action_save_as_->setShortcut(QKeySequence::SaveAs);
    action_save_as_->setStatusTip(tr("保存到新文件"));
    connect(action_save_as_, &QAction::triggered, this, &MainWindow::OnSaveFileAs);
    file_menu_->addAction(action_save_as_);

    file_menu_->addSeparator();

    action_export_xodr_ = new QAction(tr("导出XODR..."), this);
    action_export_xodr_->setStatusTip(tr("导出为XODR文件"));
    connect(action_export_xodr_, &QAction::triggered, this, &MainWindow::OnExportXodr);
    file_menu_->addAction(action_export_xodr_);

    action_export_json_ = new QAction(tr("导出JSON..."), this);
    action_export_json_->setStatusTip(tr("导出为JSON文件"));
    connect(action_export_json_, &QAction::triggered, this, &MainWindow::OnExportJson);
    file_menu_->addAction(action_export_json_);

    file_menu_->addSeparator();

    action_exit_ = new QAction(tr("退出"), this);
    action_exit_->setShortcut(QKeySequence::Quit);
    action_exit_->setStatusTip(tr("退出应用程序"));
    connect(action_exit_, &QAction::triggered, this, &MainWindow::OnExit);
    file_menu_->addAction(action_exit_);

    // 编辑菜单
    edit_menu_ = menuBar()->addMenu(tr("编辑(&E)"));

    action_undo_ = new QAction(tr("撤销"), this);
    action_undo_->setShortcut(QKeySequence::Undo);
    action_undo_->setStatusTip(tr("撤销上一个操作"));
    connect(action_undo_, &QAction::triggered, this, &MainWindow::OnUndo);
    edit_menu_->addAction(action_undo_);

    action_redo_ = new QAction(tr("重做"), this);
    action_redo_->setShortcut(QKeySequence::Redo);
    action_redo_->setStatusTip(tr("重做上一个撤销的操作"));
    connect(action_redo_, &QAction::triggered, this, &MainWindow::OnRedo);
    edit_menu_->addAction(action_redo_);

    edit_menu_->addSeparator();

    action_validate_ = new QAction(tr("验证地图"), this);
    action_validate_->setShortcut(Qt::CTRL | Qt::Key_V);
    action_validate_->setStatusTip(tr("验证地图数据"));
    connect(action_validate_, &QAction::triggered, this, &MainWindow::OnValidate);
    edit_menu_->addAction(action_validate_);

    // 视图菜单
    view_menu_ = menuBar()->addMenu(tr("视图(&V)"));

    action_zoom_in_ = new QAction(tr("放大"), this);
    action_zoom_in_->setShortcut(QKeySequence::ZoomIn);
    action_zoom_in_->setStatusTip(tr("放大视图"));
    connect(action_zoom_in_, &QAction::triggered, this, &MainWindow::OnZoomIn);
    view_menu_->addAction(action_zoom_in_);

    action_zoom_out_ = new QAction(tr("缩小"), this);
    action_zoom_out_->setShortcut(QKeySequence::ZoomOut);
    action_zoom_out_->setStatusTip(tr("缩小视图"));
    connect(action_zoom_out_, &QAction::triggered, this, &MainWindow::OnZoomOut);
    view_menu_->addAction(action_zoom_out_);

    action_zoom_fit_ = new QAction(tr("适应窗口"), this);
    action_zoom_fit_->setShortcut(Qt::CTRL | Qt::Key_0);
    action_zoom_fit_->setStatusTip(tr("适应窗口大小"));
    connect(action_zoom_fit_, &QAction::triggered, this, &MainWindow::OnZoomFit);
    view_menu_->addAction(action_zoom_fit_);

    view_menu_->addSeparator();

    action_reset_view_ = new QAction(tr("重置视图"), this);
    action_reset_view_->setShortcut(Qt::CTRL | Qt::Key_R);
    action_reset_view_->setStatusTip(tr("重置视图到初始状态"));
    connect(action_reset_view_, &QAction::triggered, this, &MainWindow::OnResetView);
    view_menu_->addAction(action_reset_view_);

    view_menu_->addSeparator();

    QAction* action_refresh = new QAction(tr("刷新"), this);
    action_refresh->setShortcut(QKeySequence::Refresh);
    action_refresh->setStatusTip(tr("刷新地图显示"));
    connect(action_refresh, &QAction::triggered, this, &MainWindow::OnRefresh);
    view_menu_->addAction(action_refresh);

    view_menu_->addSeparator();

    // 显示设置
    action_show_grid_ = new QAction(tr("显示网格"), this);
    action_show_grid_->setShortcut(Qt::CTRL | Qt::Key_G);
    action_show_grid_->setStatusTip(tr("显示/隐藏网格"));
    action_show_grid_->setCheckable(true);
    action_show_grid_->setChecked(MapSettings::Instance().show_grid());
    connect(action_show_grid_, &QAction::triggered, this, &MainWindow::OnToggleGrid);
    view_menu_->addAction(action_show_grid_);

    action_show_center_line_ = new QAction(tr("显示车道中心线"), this);
    action_show_center_line_->setStatusTip(tr("显示/隐藏车道中心线"));
    action_show_center_line_->setCheckable(true);
    action_show_center_line_->setChecked(MapSettings::Instance().show_lane_center_line());
    connect(action_show_center_line_, &QAction::triggered, this, &MainWindow::OnToggleCenterLine);
    view_menu_->addAction(action_show_center_line_);

    action_show_lane_boundary_ = new QAction(tr("显示车道边界"), this);
    action_show_lane_boundary_->setStatusTip(tr("显示/隐藏车道边界"));
    action_show_lane_boundary_->setCheckable(true);
    action_show_lane_boundary_->setChecked(MapSettings::Instance().show_lane_boundary());
    connect(action_show_lane_boundary_, &QAction::triggered, this, &MainWindow::OnToggleLaneBoundary);
    view_menu_->addAction(action_show_lane_boundary_);

    view_menu_->addSeparator();

    action_settings_ = new QAction(tr("设置..."), this);
    action_settings_->setShortcut(Qt::CTRL | Qt::Key_Comma);
    action_settings_->setStatusTip(tr("打开设置对话框"));
    connect(action_settings_, &QAction::triggered, this, &MainWindow::OnOpenSettings);
    view_menu_->addAction(action_settings_);

    // 工具菜单
    tools_menu_ = menuBar()->addMenu(tr("工具(&T)"));

    action_select_ = new QAction(tr("选择工具"), this);
    action_select_->setShortcut(Qt::Key_V);
    action_select_->setStatusTip(tr("选择道路/车道"));
    connect(action_select_, &QAction::triggered, this, &MainWindow::OnSelectTool);
    tools_menu_->addAction(action_select_);

    action_pan_ = new QAction(tr("平移工具"), this);
    action_pan_->setShortcut(Qt::Key_H);
    action_pan_->setStatusTip(tr("平移视图"));
    connect(action_pan_, &QAction::triggered, this, &MainWindow::OnPanTool);
    tools_menu_->addAction(action_pan_);

    action_zoom_ = new QAction(tr("缩放工具"), this);
    action_zoom_->setShortcut(Qt::Key_Z);
    action_zoom_->setStatusTip(tr("缩放视图"));
    connect(action_zoom_, &QAction::triggered, this, &MainWindow::OnZoomTool);
    tools_menu_->addAction(action_zoom_);

    tools_menu_->addSeparator();

    action_add_road_ = new QAction(tr("添加道路"), this);
    action_add_road_->setShortcut(Qt::Key_R);
    action_add_road_->setStatusTip(tr("添加新道路"));
    connect(action_add_road_, &QAction::triggered, this, &MainWindow::OnAddRoadTool);
    tools_menu_->addAction(action_add_road_);

    action_add_lane_ = new QAction(tr("添加车道"), this);
    action_add_lane_->setShortcut(Qt::Key_L);
    action_add_lane_->setStatusTip(tr("添加新车道"));
    connect(action_add_lane_, &QAction::triggered, this, &MainWindow::OnAddLaneTool);
    tools_menu_->addAction(action_add_lane_);

    // 帮助菜单
    help_menu_ = menuBar()->addMenu(tr("帮助(&H)"));

    QAction* action_about = new QAction(tr("关于"), this);
    action_about->setStatusTip(tr("关于本软件"));
    connect(action_about, &QAction::triggered, this, &MainWindow::OnAbout);
    help_menu_->addAction(action_about);

    QAction* action_doc = new QAction(tr("文档"), this);
    action_doc->setShortcut(QKeySequence::HelpContents);
    action_doc->setStatusTip(tr("查看文档"));
    connect(action_doc, &QAction::triggered, this, &MainWindow::OnDocumentation);
    help_menu_->addAction(action_doc);
}

void MainWindow::InitToolBar() {
    main_toolbar_ = addToolBar(tr("主工具栏"));
    main_toolbar_->setMovable(false);

    // 文件操作
    main_toolbar_->addAction(action_new_);
    main_toolbar_->addAction(action_open_);
    main_toolbar_->addAction(action_save_);

    main_toolbar_->addSeparator();

    // 编辑操作
    main_toolbar_->addAction(action_undo_);
    main_toolbar_->addAction(action_redo_);

    main_toolbar_->addSeparator();

    // 工具
    main_toolbar_->addAction(action_select_);
    main_toolbar_->addAction(action_pan_);
    main_toolbar_->addAction(action_zoom_);

    main_toolbar_->addSeparator();

    // 添加
    main_toolbar_->addAction(action_add_road_);
    main_toolbar_->addAction(action_add_lane_);
}

void MainWindow::InitStatusBar() {
    statusBar()->showMessage(tr("就绪"));

    // 添加鼠标位置显示标签
    mouse_position_label_ = new QLabel(tr("屏幕: -, -  |  地图: -, -"), this);
    mouse_position_label_->setMinimumWidth(250);
    mouse_position_label_->setAlignment(Qt::AlignRight);
    statusBar()->addPermanentWidget(mouse_position_label_);

    // 显示 MapEditor 地址的标签
    map_editor_address_label_ = new QLabel(tr("MapEditor: null"), this);
    map_editor_address_label_->setMinimumWidth(180);
    map_editor_address_label_->setAlignment(Qt::AlignRight);
    statusBar()->addPermanentWidget(map_editor_address_label_);
}

void MainWindow::CreateCentralWidget() {
    central_widget_ = new QWidget(this);
    setCentralWidget(central_widget_);

    // 创建实际组件
    road_tree_widget_ = new RoadTreeWidget(this);
    road_tree_widget_->SetMapEditor(map_editor_);
    map_view_ = new MapView(this);
    map_view_->SetMapEditor(map_editor_);
    property_panel_ = new PropertyPanel(this);
    property_panel_->SetMapEditor(map_editor_);

    // 设置布局
    QHBoxLayout* layout = new QHBoxLayout(central_widget_);

    // 左侧：道路树
    QWidget* left_panel = new QWidget;
    QVBoxLayout* left_layout = new QVBoxLayout(left_panel);
    QLabel* tree_label = new QLabel(tr("道路树"));
    left_layout->addWidget(tree_label);
    left_layout->addWidget(road_tree_widget_);
    left_panel->setMaximumWidth(280);
    layout->addWidget(left_panel);

    // 中间：地图视图
    layout->addWidget(map_view_);

    // 右侧：属性面板
    QWidget* right_panel = new QWidget;
    QVBoxLayout* right_layout = new QVBoxLayout(right_panel);
    QLabel* prop_label = new QLabel(tr("属性面板"));
    right_layout->addWidget(prop_label);
    right_layout->addWidget(property_panel_);
    right_panel->setMaximumWidth(280);
    layout->addWidget(right_panel);

    central_widget_->setLayout(layout);

    // 连接信号槽
    connect(this, &MainWindow::MapChanged, map_view_, &MapView::OnMapChanged);
    connect(this, &MainWindow::SelectionChanged, property_panel_, &PropertyPanel::ShowSelectionProperties);
    connect(road_tree_widget_, &RoadTreeWidget::ItemSelected, this, &MainWindow::OnRoadTreeItemSelected);
    connect(map_view_, &MapView::MousePositionChanged, this, &MainWindow::OnMousePositionChanged);
    connect(map_view_, &MapView::RoadCreated, this, &MainWindow::OnRoadCreated);
}

void MainWindow::UpdateUIState() {
    if (map_editor_) {
        action_undo_->setEnabled(map_editor_->CanUndo());
        action_redo_->setEnabled(map_editor_->CanRedo());
        action_save_->setEnabled(map_editor_->HasMap());
    } else {
        action_undo_->setEnabled(false);
        action_redo_->setEnabled(false);
        action_save_->setEnabled(false);
    }
}

void MainWindow::UpdateRoadTree() {
    if (road_tree_widget_) {
        road_tree_widget_->Refresh();
    }
}

void MainWindow::OnRoadTreeItemSelected(const editor::Selection& selection) {
    qDebug() << "MainWindow::OnRoadTreeItemSelected called - type:" << static_cast<int>(selection.type) 
             << "road:" << QString::fromStdString(selection.road_id);
    emit SelectionChanged(selection);
}

// 文件操作
void MainWindow::OnNewMap() {
    // 每次新建地图都创建新的 MapEditor 对象
    map_editor_ = std::make_shared<editor::MapEditor>();
    auto new_map = std::make_shared<map_base::OpenDriveMap>();
    new_map->set_name("New Map");
    new_map->set_version("1.6");
    map_editor_->SetMap(new_map);
    current_file_path_.clear();
    setWindowTitle("OpenDRIVE Map Editor - 新建地图");

    // 通知所有组件使用新的编辑器
    if (map_view_) {
        map_view_->SetMapEditor(map_editor_);
    }
    if (road_tree_widget_) {
        road_tree_widget_->SetMapEditor(map_editor_);
    }
    if (property_panel_) {
        property_panel_->SetMapEditor(map_editor_);
    }

    // 更新状态栏显示的地址
    UpdateMapEditorAddressLabel();
    UpdateUIState();
    UpdateRoadTree();
    emit MapChanged();
}

void MainWindow::UpdateMapEditorAddressLabel() {
    if (map_editor_address_label_) {
        if (map_editor_) {
            void* raw_ptr = map_editor_.get();
            map_editor_address_label_->setText(QString("MapEditor: %1").arg(QString::number(reinterpret_cast<quintptr>(raw_ptr), 16).prepend("0x")));
        } else {
            map_editor_address_label_->setText("MapEditor: null");
        }
    }
}

void MainWindow::OnOpenFile() {
    QString file_path = QFileDialog::getOpenFileName(
        this,
        tr("打开OpenDRIVE文件"),
        QString(),
        tr("OpenDRIVE文件 (*.xodr);;所有文件 (*.*)"));

    if (!file_path.isEmpty()) {
        // 加载文件
        map_base::XodrReader reader;
        auto map = reader.read(file_path.toStdString());

        if (map) {
            // 每次打开文件都创建新的 MapEditor 对象
            map_editor_ = std::make_shared<editor::MapEditor>();
            map_editor_->SetMap(std::shared_ptr<map_base::OpenDriveMap>(map.release()));
            current_file_path_ = file_path;
            setWindowTitle("OpenDRIVE Map Editor - " + file_path);

            // 通知所有组件使用新的编辑器
            if (map_view_) {
                map_view_->SetMapEditor(map_editor_);
            }
            if (road_tree_widget_) {
                road_tree_widget_->SetMapEditor(map_editor_);
            }
            if (property_panel_) {
                property_panel_->SetMapEditor(map_editor_);
            }

            // 更新状态栏显示的地址
            UpdateMapEditorAddressLabel();
            UpdateUIState();
            UpdateRoadTree();
            emit MapChanged();
            
            // 自动适应窗口
            if (map_view_) {
                map_view_->ZoomFit();
            }
            
            statusBar()->showMessage(tr("已打开: ") + file_path);
        } else {
            QMessageBox::warning(this, tr("打开失败"),
                tr("无法打开文件: ") + QString::fromStdString(reader.error_message()));
        }
    }
}

void MainWindow::OnSaveFile() {
    if (!current_file_path_.isEmpty() && map_editor_) {
        auto map = map_editor_->GetMap();
        qDebug() << "保存地图: 道路数量 = " << (map ? map->num_roads() : 0);
        qDebug() << "保存路径: " << current_file_path_;

        // 列出所有道路
        if (map) {
            for (size_t i = 0; i < map->num_roads(); ++i) {
                const auto* road = map->get_road(i);
                if (road) {
                    qDebug() << "  道路 " << i << ": id=" << road->id().c_str()
                             << ", name=" << road->name().c_str()
                             << ", length=" << road->length()
                             << ", lane_sections=" << road->num_lane_sections();
                }
            }
        }

        if (!map) {
            qWarning() << "地图为空，无法保存";
            QMessageBox::warning(this, tr("保存失败"), tr("地图未初始化"));
            return;
        }

        if (map_editor_->ExportToXodr(current_file_path_.toStdString())) {
            statusBar()->showMessage(tr("已保存: ") + current_file_path_);
        } else {
            QMessageBox::warning(this, tr("保存失败"), tr("无法保存文件"));
        }
    } else {
        qDebug() << "当前文件路径为空，执行另存为";
        OnSaveFileAs();
    }
}

void MainWindow::OnSaveFileAs() {
    QString file_path = QFileDialog::getSaveFileName(
        this,
        tr("保存OpenDRIVE文件"),
        QString(),
        tr("OpenDRIVE文件 (*.xodr);;所有文件 (*.*)"));

    if (!file_path.isEmpty()) {
        if (!file_path.endsWith(".xodr", Qt::CaseInsensitive)) {
            file_path += ".xodr";
        }
        current_file_path_ = file_path;
        OnSaveFile();
        setWindowTitle("OpenDRIVE Map Editor - " + file_path);
    }
}

void MainWindow::OnExportXodr() {
    QString file_path = QFileDialog::getSaveFileName(
        this,
        tr("导出XODR文件"),
        QString(),
        tr("OpenDRIVE文件 (*.xodr);;所有文件 (*.*)"));

    if (!file_path.isEmpty() && map_editor_) {
        if (!file_path.endsWith(".xodr", Qt::CaseInsensitive)) {
            file_path += ".xodr";
        }
        if (map_editor_->ExportToXodr(file_path.toStdString())) {
            statusBar()->showMessage(tr("已导出: ") + file_path);
        } else {
            QMessageBox::warning(this, tr("导出失败"), tr("无法导出文件"));
        }
    }
}

void MainWindow::OnExportJson() {
    QString file_path = QFileDialog::getSaveFileName(
        this,
        tr("导出JSON文件"),
        QString(),
        tr("JSON文件 (*.json);;所有文件 (*.*)"));

    if (!file_path.isEmpty() && map_editor_) {
        if (!file_path.endsWith(".json", Qt::CaseInsensitive)) {
            file_path += ".json";
        }
        if (map_editor_->ExportToJson(file_path.toStdString())) {
            statusBar()->showMessage(tr("已导出: ") + file_path);
        } else {
            QMessageBox::warning(this, tr("导出失败"), tr("无法导出文件"));
        }
    }
}

void MainWindow::OnExit() {
    close();
}

// 编辑操作
void MainWindow::OnUndo() {
    qDebug() << "OnUndo called, CanUndo:" << (map_editor_ ? map_editor_->CanUndo() : false);
    qDebug() << "Undo stack size:" << (map_editor_ ? map_editor_->UndoStackSize() : 0);
    if (map_editor_ && map_editor_->CanUndo()) {
        map_editor_->Undo();
        UpdateUIState();
        // 刷新道路树和地图视图
        UpdateRoadTree();
        if (map_view_) {
            map_view_->Refresh();
        }
        emit MapChanged();
        statusBar()->showMessage(tr("已撤销"));
        qDebug() << "After undo, roads count:" << (map_editor_->GetMap() ? map_editor_->GetMap()->num_roads() : 0);
    }
}

void MainWindow::OnRedo() {
    qDebug() << "OnRedo called, CanRedo:" << (map_editor_ ? map_editor_->CanRedo() : false);
    qDebug() << "Redo stack size:" << (map_editor_ ? map_editor_->RedoStackSize() : 0);
    if (map_editor_ && map_editor_->CanRedo()) {
        map_editor_->Redo();
        UpdateUIState();
        // 刷新道路树和地图视图
        UpdateRoadTree();
        if (map_view_) {
            map_view_->Refresh();
        }
        emit MapChanged();
        statusBar()->showMessage(tr("已重做"));
        qDebug() << "After redo, roads count:" << (map_editor_->GetMap() ? map_editor_->GetMap()->num_roads() : 0);
    }
}

void MainWindow::OnValidate() {
    if (map_editor_ && map_editor_->HasMap()) {
        auto errors = map_editor_->Validate();
        if (errors.empty()) {
            QMessageBox::information(this, tr("验证结果"), tr("验证通过，没有错误！"));
        } else {
            QString message = tr("发现 %1 个错误，%2 个警告")
                .arg(errors.size())
                .arg(0);  // TODO: 计算警告数量
            QMessageBox::warning(this, tr("验证结果"), message);
        }
        statusBar()->showMessage(tr("验证完成"));
    }
}

// 视图操作
void MainWindow::OnZoomIn() {
    if (map_view_) {
        map_view_->ZoomIn();
    }
    statusBar()->showMessage(tr("放大"));
}

void MainWindow::OnZoomOut() {
    if (map_view_) {
        map_view_->ZoomOut();
    }
    statusBar()->showMessage(tr("缩小"));
}

void MainWindow::OnZoomFit() {
    if (map_view_) {
        map_view_->ZoomFit();
    }
    statusBar()->showMessage(tr("适应窗口"));
}

void MainWindow::OnResetView() {
    if (map_view_) {
        map_view_->ResetView();
    }
    statusBar()->showMessage(tr("重置视图"));
}

void MainWindow::OnRefresh() {
    UpdateRoadTree();
    if (map_view_) {
        map_view_->Refresh();
    }
    if (property_panel_) {
        property_panel_->Refresh();
    }
    statusBar()->showMessage(tr("已刷新"));
}

// 工具操作
void MainWindow::OnSelectTool() {
    current_tool_ = ToolType::SELECT;
    if (map_view_) {
        map_view_->SetTool(EditTool::SELECT);
    }
    statusBar()->showMessage(tr("当前工具: 选择"));
}

void MainWindow::OnPanTool() {
    current_tool_ = ToolType::PAN;
    if (map_view_) {
        map_view_->SetTool(EditTool::PAN);
    }
    statusBar()->showMessage(tr("当前工具: 平移"));
}

void MainWindow::OnZoomTool() {
    current_tool_ = ToolType::ZOOM;
    if (map_view_) {
        map_view_->SetTool(EditTool::ZOOM);
    }
    statusBar()->showMessage(tr("当前工具: 缩放"));
}

void MainWindow::OnAddRoadTool() {
    current_tool_ = ToolType::ADD_ROAD;
    if (map_view_) {
        map_view_->SetTool(EditTool::ADD_ROAD);
    }

    // 打开道路编辑器对话框
    if (!road_editor_dialog_) {
        road_editor_dialog_ = new RoadEditorDialog(this);
        connect(road_editor_dialog_, &RoadEditorDialog::RoadCreated,
                this, &MainWindow::OnRoadCreated);
        printf("RoadEditorDialog created\n");
    }
    road_editor_dialog_->SetMode(RoadEditorDialog::Mode::CREATE);
    road_editor_dialog_->show();
    road_editor_dialog_->raise();
    road_editor_dialog_->activateWindow();

    statusBar()->showMessage(tr("当前工具: 添加道路"));
}

void MainWindow::OnAddLaneTool() {
    current_tool_ = ToolType::ADD_LANE;
    if (map_view_) {
        map_view_->SetTool(EditTool::ADD_LANE);
    }

    // 打开车道编辑器对话框
    if (!lane_editor_dialog_) {
        lane_editor_dialog_ = new LaneEditorDialog(this);
        connect(lane_editor_dialog_, &LaneEditorDialog::LaneCreated,
                this, &MainWindow::OnLaneCreated);
    }
    lane_editor_dialog_->SetMode(LaneEditorDialog::Mode::CREATE);
    lane_editor_dialog_->show();
    lane_editor_dialog_->raise();
    lane_editor_dialog_->activateWindow();

    statusBar()->showMessage(tr("当前工具: 添加车道"));
}

// 帮助
void MainWindow::OnAbout() {
    QMessageBox::about(this, tr("关于"),
        tr("OpenDRIVE Map Editor\n\n"
           "版本: 0.1.0\n\n"
           "一个用于编辑OpenDRIVE格式地图的编辑器。"));
}

void MainWindow::OnDocumentation() {
    QMessageBox::information(this, tr("文档"),
        tr("请访问项目文档获取帮助。"));
}

void MainWindow::OnOpenSettings() {
    if (!settings_dialog_) {
        settings_dialog_ = new SettingsDialog(this);
    }
    settings_dialog_->show();
    settings_dialog_->activateWindow();
    settings_dialog_->raise();
}

void MainWindow::OnToggleGrid() {
    bool show = action_show_grid_->isChecked();
    MapSettings::Instance().set_show_grid(show);
    if (map_view_) {
        map_view_->Refresh();
    }
}

void MainWindow::OnToggleCenterLine() {
    bool show = action_show_center_line_->isChecked();
    MapSettings::Instance().set_show_lane_center_line(show);
    if (map_view_) {
        map_view_->Refresh();
    }
}

void MainWindow::OnToggleLaneBoundary() {
    bool show = action_show_lane_boundary_->isChecked();
    MapSettings::Instance().set_show_lane_boundary(show);
    if (map_view_) {
        map_view_->Refresh();
    }
}

void MainWindow::closeEvent(QCloseEvent* event) {
    // TODO: 检查是否有未保存的更改
    event->accept();
}

void MainWindow::OnMousePositionChanged(const QPoint& screen_pos, const map_base::Point2d& world_pos) {
    if (mouse_position_label_) {
        QString text = QString("屏幕: %1, %2  |  地图: %3, %4")
            .arg(screen_pos.x())
            .arg(screen_pos.y())
            .arg(world_pos.x(), 0, 'f', 2)
            .arg(world_pos.y(), 0, 'f', 2);
        mouse_position_label_->setText(text);
    }
}

void MainWindow::OnRoadCreated(const QString& road_id, const QString& name,
                              double length, double x, double y, double heading) {
    if (map_editor_) {
        // 创建道路
        printf("OnRoadCreated called - road_id: %s, name: %s, length: %f, x: %f, y: %f, heading: %f\n", 
            road_id.toStdString().c_str(), name.toStdString().c_str(), length, x, y, heading);
        auto road = std::make_unique<map_base::Road>(road_id.toStdString());
        road->set_name(name.toStdString());

        // 创建直线几何元素
        auto line = std::make_unique<map_base::Line>(0.0, x, y, heading, length);
        road->plan_view().add_geometry(std::move(line));

        // 创建默认车道段（包含中心线车道）
        auto lane_section = std::make_unique<map_base::LaneSection>(0.0);

        // 添加中心车道（id=0）- OpenDRIVE标准要求每个laneSection必须有center lane
        auto center_lane = std::make_unique<map_base::Lane>(0);
        center_lane->set_type(map_base::LaneType::kDriving);
        lane_section->add_lane(std::move(center_lane));

        // 添加左侧车道（假设默认宽度3.5m）
        auto left_lane = std::make_unique<map_base::Lane>(1);
        left_lane->set_type(map_base::LaneType::kDriving);
        left_lane->add_width(std::make_unique<map_base::LaneWidth>(0.0, 3.5, 0.0, 0.0, 0.0));  // offset, a, b, c, d 系数
        lane_section->add_lane(std::move(left_lane));

        // 添加右侧车道
        auto right_lane = std::make_unique<map_base::Lane>(-1);
        right_lane->set_type(map_base::LaneType::kDriving);
        right_lane->add_width(std::make_unique<map_base::LaneWidth>(0.0, 3.5, 0.0, 0.0, 0.0));
        lane_section->add_lane(std::move(right_lane));

        road->add_lane_section(std::move(lane_section));

        // 添加到地图编辑器
        map_editor_->AddRoad(std::move(road));
        qDebug() << "After AddRoad, CanUndo:" << map_editor_->CanUndo();
        qDebug() << "After AddRoad, Undo stack size:" << map_editor_->UndoStackSize();

        // 调试：检查道路是否添加成功
        auto map = map_editor_->GetMap();
        qDebug() << "添加道路后，地图中道路数量: " << (map ? map->num_roads() : 0);
        if (map && map->num_roads() > 0) {
            const auto* last_road = map->get_road(map->num_roads() - 1);
            if (last_road) {
                qDebug() << "最后添加的道路: id=" << last_road->id().c_str()
                         << ", name=" << last_road->name().c_str()
                         << ", length=" << last_road->length();
            }
        }

        // 刷新界面
        UpdateUIState();
        UpdateRoadTree();
        if (map_view_) {
            map_view_->Refresh();
        }
        emit MapChanged();
        statusBar()->showMessage(tr("已创建道路: ") + name);
    }
}

void MainWindow::OnLaneCreated(int lane_id, const QString& type,
                              double a, double b, double c, double d) {
    if (map_editor_) {
        // 检查是否有选中的道路
        const auto& selection = map_editor_->GetSelection();
        if (selection.empty()) {
            QMessageBox::warning(this, tr("警告"), tr("请先在道路树或地图中选择一条道路"));
            return;
        }

        // 查找选中的道路
        std::string road_id;
        for (const auto& sel : selection) {
            if (sel.type == editor::SelectableType::ROAD) {
                road_id = sel.road_id;
                break;
            }
        }

        if (road_id.empty()) {
            QMessageBox::warning(this, tr("警告"), tr("请先选择一条道路"));
            return;
        }

        // 获取地图和道路
        auto map = map_editor_->GetMap();
        if (!map) {
            QMessageBox::warning(this, tr("警告"), tr("地图不存在"));
            return;
        }

        auto* road = map->get_road(road_id);
        if (!road) {
            QMessageBox::warning(this, tr("警告"), tr("道路不存在"));
            return;
        }

        // 转换车道类型字符串到枚举
        map_base::LaneType lane_type = map_base::LaneType::kDriving;
        if (type == "driving") {
            lane_type = map_base::LaneType::kDriving;
        } else if (type == "shoulder") {
            lane_type = map_base::LaneType::kShoulder;
        } else if (type == "stop") {
            lane_type = map_base::LaneType::kStop;
        } else if (type == "border") {
            lane_type = map_base::LaneType::kBorder;
        } else if (type == "restricted") {
            lane_type = map_base::LaneType::kRestricted;
        } else if (type == "parking") {
            lane_type = map_base::LaneType::kSidewalk;
        } else if (type == "none") {
            lane_type = map_base::LaneType::kNone;
        }

        // 获取或创建车道段
        map_base::LaneSection* lane_section = nullptr;
        if (road->num_lane_sections() > 0) {
            lane_section = road->get_lane_section(0);
        } else {
            // 创建新的车道段
            auto new_section = std::make_unique<map_base::LaneSection>(0.0);
            lane_section = new_section.get();
            road->add_lane_section(std::move(new_section));
        }

        // 创建车道
        auto lane = std::make_unique<map_base::Lane>(lane_id);
        lane->set_type(lane_type);
        lane->add_width(std::make_unique<map_base::LaneWidth>(0.0, a, b, c, d));
        lane_section->add_lane(std::move(lane));

        // 刷新界面
        UpdateRoadTree();
        if (map_view_) {
            map_view_->Refresh();
        }
        emit MapChanged();
        statusBar()->showMessage(tr("已创建车道"));
    }
}

}  // namespace display
