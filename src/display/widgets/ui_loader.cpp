#include "ui_loader.h"

#include <QApplication>
#include <QDebug>

namespace display {

UiLoader::UiLoader(QObject* parent)
    : QObject(parent) {
    loader_ = std::make_unique<QUiLoader>();
}

QWidget* UiLoader::LoadUi(const QString& ui_file) {
    QFile file(ui_file);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "Cannot open UI file:" << ui_file;
        return nullptr;
    }

    QWidget* widget = loader_->load(&file);
    file.close();

    if (!widget) {
        qWarning() << "Failed to load UI from:" << ui_file;
        return nullptr;
    }

    // 根据文件名缓存对应的窗口指针
    if (ui_file.contains("main_window")) {
        main_window_ = widget;
    } else if (ui_file.contains("road_editor_dialog")) {
        road_editor_dialog_ = widget;
    } else if (ui_file.contains("lane_editor_dialog")) {
        lane_editor_dialog_ = widget;
    }

    emit UiLoaded(widget);
    return widget;
}

QObject* UiLoader::FindChild(QWidget* parent, const QString& object_name) {
    if (!parent) {
        return nullptr;
    }
    return parent->findChild<QObject*>(object_name);
}

QString UiLoader::GetUiFilePath(const QString& ui_name) {
    // 查找UI文件路径
    // 优先从当前目录查找，然后从应用程序目录查找
    QStringList search_paths = {
        QApplication::applicationDirPath() + "/ui/" + ui_name,
        QCoreApplication::applicationDirPath() + "/../share/opendrive_editor/ui/" + ui_name,
        ":/ui/" + ui_name,  // Qt资源系统
        "ui/" + ui_name,    // 相对路径
        ui_name              // 直接路径
    };

    for (const QString& path : search_paths) {
        if (QFile::exists(path)) {
            return path;
        }
    }

    // 如果都找不到，返回最后一个路径（用于显示错误信息）
    return search_paths.last();
}

}  // namespace display

