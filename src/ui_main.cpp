/**
 * @file ui_main.cpp
 * @brief UI测试程序 - 用于测试Qt UI界面
 *
 * 使用 display::MainWindow 类和 MapEditor
 */

#include <QApplication>
#include <QDebug>
#include <QTreeWidget>
#include <QTreeWidgetItem>

#include "display/main_window/main_window.h"
#include "display/settings/map_settings.h"
#include "editor/map_editor.h"
#include "map_base/open_drive_map.h"
#include "map_base/lane/road.h"
#include "map_base/geometry/line.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    app.setApplicationName("OpenDRIVE Map Editor");
    app.setApplicationVersion("0.1.0");
    app.setOrganizationName("OpenDRIVE Editor");

    // 加载设置
    display::MapSettings::Instance().Load();

    // 创建地图编辑器
    auto map_editor = std::make_shared<editor::MapEditor>();

    // 创建一个测试地图
    auto test_map = std::make_shared<map_base::OpenDriveMap>();
    test_map->set_name("Test Map");
    test_map->set_version("1.6");

    // 添加一条测试道路
    map_base::RoadPtr road = std::make_unique<map_base::Road>("road_001");
    road->set_name("Test Road 1");
    auto line = std::make_unique<map_base::Line>(0.0, 0.0, 0.0, 0.0, 100.0);
    road->plan_view().add_geometry(std::move(line));
    test_map->add_road(std::move(road));

    // 设置地图到编辑器
    map_editor->SetMap(test_map);

    // 创建主窗口并设置编辑器
    display::MainWindow main_window;
    main_window.SetMapEditor(map_editor);

    qDebug() << "Main window created with MapEditor!";

    // 显示主窗口
    main_window.show();

    qDebug() << "=== UI Test Started ===";
    qDebug() << "Main window geometry:" << main_window.geometry().width() << "x" << main_window.geometry().height();

    return app.exec();
}
