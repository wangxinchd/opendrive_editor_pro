#include "map_settings.h"

#include <QCoreApplication>

namespace display {

MapSettings& MapSettings::Instance() {
    static MapSettings instance;
    return instance;
}

MapSettings::MapSettings() {
    settings_.setIniCodec("UTF-8");
}

void MapSettings::Load() {
    settings_.beginGroup("Display");
    show_grid_ = settings_.value("show_grid", true).toBool();
    grid_spacing_ = settings_.value("grid_spacing", 10.0).toDouble();
    grid_color_ = QColor(settings_.value("grid_color", "#CCCCCC").toString());
    show_reference_line_ = settings_.value("show_reference_line", true).toBool();
    reference_line_color_ = QColor(settings_.value("reference_line_color", "#FF0000").toString());
    show_lane_center_line_ = settings_.value("show_lane_center_line", true).toBool();
    lane_center_line_color_ = QColor(settings_.value("lane_center_line_color", "#808080").toString());
    lane_center_line_style_ = static_cast<Qt::PenStyle>(settings_.value("lane_center_line_style", static_cast<int>(Qt::DotLine)).toInt());
    show_lane_boundary_ = settings_.value("show_lane_boundary", true).toBool();
    lane_boundary_color_ = QColor(settings_.value("lane_boundary_color", "#0000FF").toString());
    background_color_ = QColor(settings_.value("background_color", "#FFFFFF").toString());
    settings_.endGroup();

    settings_.beginGroup("RoadElements");
    road_fill_color_ = QColor(settings_.value("road_fill_color", "#E0E0E0").toString());
    lane_color_forward_ = QColor(settings_.value("lane_color_forward", "#808080").toString());
    lane_color_reverse_ = QColor(settings_.value("lane_color_reverse", "#A0A0A0").toString());
    selection_color_ = QColor(settings_.value("selection_color", "#FFFF00").toString());
    junction_color_ = QColor(settings_.value("junction_color", "#90EE90").toString());
    settings_.endGroup();

    emit SettingsChanged();
}

void MapSettings::Save() {
    settings_.beginGroup("Display");
    settings_.setValue("show_grid", show_grid_);
    settings_.setValue("grid_spacing", grid_spacing_);
    settings_.setValue("grid_color", grid_color_.name());
    settings_.setValue("show_reference_line", show_reference_line_);
    settings_.setValue("reference_line_color", reference_line_color_.name());
    settings_.setValue("show_lane_center_line", show_lane_center_line_);
    settings_.setValue("lane_center_line_color", lane_center_line_color_.name());
    settings_.setValue("lane_center_line_style", static_cast<int>(lane_center_line_style_));
    settings_.setValue("show_lane_boundary", show_lane_boundary_);
    settings_.setValue("lane_boundary_color", lane_boundary_color_.name());
    settings_.setValue("background_color", background_color_.name());
    settings_.endGroup();

    settings_.beginGroup("RoadElements");
    settings_.setValue("road_fill_color", road_fill_color_.name());
    settings_.setValue("lane_color_forward", lane_color_forward_.name());
    settings_.setValue("lane_color_reverse", lane_color_reverse_.name());
    settings_.setValue("selection_color", selection_color_.name());
    settings_.setValue("junction_color", junction_color_.name());
    settings_.endGroup();
}

}  // namespace display

