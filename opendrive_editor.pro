QT += core gui widgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# 项目名称
TARGET = opendrive_editor_ui

# 输出目录
DESTDIR = $$PWD/build
OBJECTS_DIR = $$PWD/build/obj
MOC_DIR = $$PWD/build/moc
RCC_DIR = $$PWD/build/rcc
UI_DIR = $$PWD/build/ui

# 源代码目录
SRC_DIR = $$PWD/src

# 头文件包含路径
INCLUDEPATH += $$SRC_DIR
INCLUDEPATH += $$SRC_DIR/map_base
INCLUDEPATH += $$SRC_DIR/map_base/geometry
INCLUDEPATH += $$SRC_DIR/map_base/lane
INCLUDEPATH += $$SRC_DIR/map_io
INCLUDEPATH += $$SRC_DIR/editor
INCLUDEPATH += $$SRC_DIR/display
INCLUDEPATH += $$SRC_DIR/display/main_window
INCLUDEPATH += $$SRC_DIR/display/widgets
INCLUDEPATH += $$SRC_DIR/display/dialogs
INCLUDEPATH += $$PWD/third_party/pugixml

# 源文件 - map_base
SOURCES += \
    $$SRC_DIR/map_base/geometry/point2d.cpp \
    $$SRC_DIR/map_base/geometry/pose2d.cpp \
    $$SRC_DIR/map_base/geometry/line.cpp \
    $$SRC_DIR/map_base/geometry/arc.cpp \
    $$SRC_DIR/map_base/geometry/spiral.cpp \
    $$SRC_DIR/map_base/geometry/param_poly3.cpp \
    $$SRC_DIR/map_base/geometry/plan_view.cpp \
    $$SRC_DIR/map_base/lane/lane.cpp \
    $$SRC_DIR/map_base/lane/lane_section.cpp \
    $$SRC_DIR/map_base/lane/road.cpp \
    $$SRC_DIR/map_base/open_drive_map.cpp \
    $$SRC_DIR/map_base/junction.cpp

# 源文件 - map_io
SOURCES += \
    $$SRC_DIR/map_io/xodr_reader.cpp \
    $$SRC_DIR/map_io/xodr_writer.cpp \
    $$SRC_DIR/map_io/xodr_validator.cpp

# 源文件 - editor
SOURCES += \
    $$SRC_DIR/editor/edit_operation.cpp \
    $$SRC_DIR/editor/map_editor.cpp \
    $$SRC_DIR/editor/validation_engine.cpp

# 源文件 - display
SOURCES += \
    $$SRC_DIR/display/main_window/main_window.cpp \
    $$SRC_DIR/display/widgets/road_tree_widget.cpp \
    $$SRC_DIR/display/widgets/map_view.cpp \
    $$SRC_DIR/display/widgets/property_panel.cpp \
    $$SRC_DIR/display/widgets/map_graphics_view.cpp \
    $$SRC_DIR/display/dialogs/road_editor_dialog.cpp \
    $$SRC_DIR/display/dialogs/lane_editor_dialog.cpp

# UI文件
FORMS += \
    $$SRC_DIR/display/main_window/main_window.ui \
    $$SRC_DIR/display/dialogs/road_editor_dialog.ui \
    $$SRC_DIR/display/dialogs/lane_editor_dialog.ui \
    $$SRC_DIR/display/dialogs/settings_dialog.ui

# 主程序
SOURCES += \
    $$SRC_DIR/ui_main.cpp

# 头文件 - map_base
HEADERS += \
    $$SRC_DIR/map_base/geometry/point2d.h \
    $$SRC_DIR/map_base/geometry/pose2d.h \
    $$SRC_DIR/map_base/geometry/line.h \
    $$SRC_DIR/map_base/geometry/arc.h \
    $$SRC_DIR/map_base/geometry/spiral.h \
    $$SRC_DIR/map_base/geometry/param_poly3.h \
    $$SRC_DIR/map_base/geometry/plan_view.h \
    $$SRC_DIR/map_base/geometry/geometry.h \
    $$SRC_DIR/map_base/lane/lane.h \
    $$SRC_DIR/map_base/lane/lane_section.h \
    $$SRC_DIR/map_base/lane/road.h \
    $$SRC_DIR/map_base/open_drive_map.h \
    $$SRC_DIR/map_base/junction.h

# 头文件 - map_io
HEADERS += \
    $$SRC_DIR/map_io/xodr_reader.h \
    $$SRC_DIR/map_io/xodr_writer.h \
    $$SRC_DIR/map_io/xodr_validator.h

# 头文件 - editor
HEADERS += \
    $$SRC_DIR/editor/edit_operation.h \
    $$SRC_DIR/editor/map_editor.h \
    $$SRC_DIR/editor/validation_engine.h

# 头文件 - display
HEADERS += \
    $$SRC_DIR/display/main_window/main_window.h \
    $$SRC_DIR/display/widgets/road_tree_widget.h \
    $$SRC_DIR/display/widgets/map_view.h \
    $$SRC_DIR/display/widgets/property_panel.h \
    $$SRC_DIR/display/widgets/map_graphics_view.h \
    $$SRC_DIR/display/dialogs/road_editor_dialog.h \
    $$SRC_DIR/display/dialogs/lane_editor_dialog.h

# pugixml头文件
HEADERS += \
    $$PWD/third_party/pugixml/pugixml.hpp \
    $$PWD/third_party/pugixml/pugiconfig.hpp

# 第三方库 - Eigen3
# Linux系统通常自带Eigen3，如果找不到可以注释掉下面的行
# unix:!macx:INCLUDEPATH += /usr/include/eigen3

# 预编译宏
DEFINES += QT_DEPRECATED_WARNINGS

# Qt Creator会自动处理MOC，但需要确保以下设置
QT_MOC_EXPAND_MACROS

# 部署设置
win32 {
    QT += core gui
} else:unix {
    QT += core gui
}




