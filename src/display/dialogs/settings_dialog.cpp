#include "settings_dialog.h"

#include <QCloseEvent>
#include <QColorDialog>
#include <QCheckBox>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QDialogButtonBox>

#include "settings/map_settings.h"

#include "ui_settings_dialog.h"

namespace display {

SettingsDialog::SettingsDialog(QWidget* parent)
    : QDialog(parent) {
    ui = new Ui::SettingsDialog;
    ui->setupUi(this);

    InitUI();
    ConnectSignals();
}

SettingsDialog::~SettingsDialog() {
    delete ui;
}

void SettingsDialog::InitUI() {
    // 设置为非模态对话框，可以独立拖动
    setModal(false);
    
    // 设置窗口标志，使其成为独立窗口
    setWindowFlags(windowFlags() | Qt::Window | Qt::WindowTitleHint | Qt::CustomizeWindowHint);
    
    // 初始化显示设置
    ui->showGridCheck->setChecked(MapSettings::Instance().show_grid());
    ui->gridSpacingSpin->setValue(MapSettings::Instance().grid_spacing());
    ui->showCenterLineCheck->setChecked(MapSettings::Instance().show_reference_line());
    ui->showLaneCenterLineCheck->setChecked(MapSettings::Instance().show_lane_center_line());
    ui->showLaneBoundaryCheck->setChecked(MapSettings::Instance().show_lane_boundary());

    UpdateColorButtons();
}

void SettingsDialog::UpdateColorButtons() {
    ui->gridColorBtn->setStyleSheet(QString("background-color: %1").arg(
        MapSettings::Instance().grid_color().name()));
    ui->centerLineColorBtn->setStyleSheet(QString("background-color: %1").arg(
        MapSettings::Instance().reference_line_color().name()));
    ui->laneCenterLineColorBtn->setStyleSheet(QString("background-color: %1").arg(
        MapSettings::Instance().lane_center_line_color().name()));
    ui->laneBoundaryColorBtn->setStyleSheet(QString("background-color: %1").arg(
        MapSettings::Instance().lane_boundary_color().name()));
    ui->backgroundColorBtn->setStyleSheet(QString("background-color: %1").arg(
        MapSettings::Instance().background_color().name()));

    ui->roadFillColorBtn->setStyleSheet(QString("background-color: %1").arg(
        MapSettings::Instance().road_fill_color().name()));
    ui->laneColorForwardBtn->setStyleSheet(QString("background-color: %1").arg(
        MapSettings::Instance().lane_color_forward().name()));
    ui->laneColorReverseBtn->setStyleSheet(QString("background-color: %1").arg(
        MapSettings::Instance().lane_color_reverse().name()));
    ui->selectionColorBtn->setStyleSheet(QString("background-color: %1").arg(
        MapSettings::Instance().selection_color().name()));
    ui->junctionColorBtn->setStyleSheet(QString("background-color: %1").arg(
        MapSettings::Instance().junction_color().name()));
}

void SettingsDialog::ConnectSignals() {
    // 显示设置
    connect(ui->showGridCheck, &QCheckBox::toggled, this, &SettingsDialog::OnShowGridToggled);
    connect(ui->gridSpacingSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &SettingsDialog::OnGridSpacingChanged);
    connect(ui->gridColorBtn, &QPushButton::clicked, this, &SettingsDialog::OnGridColorClicked);
    connect(ui->showCenterLineCheck, &QCheckBox::toggled, this, &SettingsDialog::OnShowCenterLineToggled);
    connect(ui->centerLineColorBtn, &QPushButton::clicked, this, &SettingsDialog::OnCenterLineColorClicked);
    connect(ui->showLaneCenterLineCheck, &QCheckBox::toggled, this, &SettingsDialog::OnShowLaneCenterLineToggled);
    connect(ui->laneCenterLineColorBtn, &QPushButton::clicked, this, &SettingsDialog::OnLaneCenterLineColorClicked);
    connect(ui->showLaneBoundaryCheck, &QCheckBox::toggled, this, &SettingsDialog::OnShowLaneBoundaryToggled);
    connect(ui->laneBoundaryColorBtn, &QPushButton::clicked, this, &SettingsDialog::OnLaneBoundaryColorClicked);
    connect(ui->backgroundColorBtn, &QPushButton::clicked, this, &SettingsDialog::OnBackgroundColorClicked);

    // 道路元素颜色
    connect(ui->roadFillColorBtn, &QPushButton::clicked, this, &SettingsDialog::OnRoadFillColorClicked);
    connect(ui->laneColorForwardBtn, &QPushButton::clicked, this, &SettingsDialog::OnLaneColorForwardClicked);
    connect(ui->laneColorReverseBtn, &QPushButton::clicked, this, &SettingsDialog::OnLaneColorReverseClicked);
    connect(ui->selectionColorBtn, &QPushButton::clicked, this, &SettingsDialog::OnSelectionColorClicked);
    connect(ui->junctionColorBtn, &QPushButton::clicked, this, &SettingsDialog::OnJunctionColorClicked);

    // 按钮
    connect(ui->buttonBox, &QDialogButtonBox::accepted, this, &SettingsDialog::OnAccepted);
    connect(ui->buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
    connect(ui->buttonBox->button(QDialogButtonBox::Apply), &QPushButton::clicked,
            this, &SettingsDialog::OnApplyClicked);
}

void SettingsDialog::OnShowGridToggled(bool checked) {
    MapSettings::Instance().set_show_grid(checked);
}

void SettingsDialog::OnGridSpacingChanged(double spacing) {
    MapSettings::Instance().set_grid_spacing(spacing);
}

void SettingsDialog::OnGridColorClicked() {
    QColor color = QColorDialog::getColor(MapSettings::Instance().grid_color(), this);
    if (color.isValid()) {
        MapSettings::Instance().set_grid_color(color);
        UpdateColorButtons();
    }
}

void SettingsDialog::OnShowCenterLineToggled(bool checked) {
    MapSettings::Instance().set_show_reference_line(checked);
}

void SettingsDialog::OnCenterLineColorClicked() {
    QColor color = QColorDialog::getColor(MapSettings::Instance().reference_line_color(), this);
    if (color.isValid()) {
        MapSettings::Instance().set_reference_line_color(color);
        UpdateColorButtons();
    }
}

void SettingsDialog::OnShowLaneCenterLineToggled(bool checked) {
    MapSettings::Instance().set_show_lane_center_line(checked);
}

void SettingsDialog::OnLaneCenterLineColorClicked() {
    QColor color = QColorDialog::getColor(MapSettings::Instance().lane_center_line_color(), this);
    if (color.isValid()) {
        MapSettings::Instance().set_lane_center_line_color(color);
        UpdateColorButtons();
    }
}

void SettingsDialog::OnShowLaneBoundaryToggled(bool checked) {
    MapSettings::Instance().set_show_lane_boundary(checked);
}

void SettingsDialog::OnLaneBoundaryColorClicked() {
    QColor color = QColorDialog::getColor(MapSettings::Instance().lane_boundary_color(), this);
    if (color.isValid()) {
        MapSettings::Instance().set_lane_boundary_color(color);
        UpdateColorButtons();
    }
}

void SettingsDialog::OnBackgroundColorClicked() {
    QColor color = QColorDialog::getColor(MapSettings::Instance().background_color(), this);
    if (color.isValid()) {
        MapSettings::Instance().set_background_color(color);
        UpdateColorButtons();
    }
}

void SettingsDialog::OnRoadFillColorClicked() {
    QColor color = QColorDialog::getColor(MapSettings::Instance().road_fill_color(), this);
    if (color.isValid()) {
        MapSettings::Instance().set_road_fill_color(color);
        UpdateColorButtons();
    }
}

void SettingsDialog::OnLaneColorForwardClicked() {
    QColor color = QColorDialog::getColor(MapSettings::Instance().lane_color_forward(), this);
    if (color.isValid()) {
        MapSettings::Instance().set_lane_color_forward(color);
        UpdateColorButtons();
    }
}

void SettingsDialog::OnLaneColorReverseClicked() {
    QColor color = QColorDialog::getColor(MapSettings::Instance().lane_color_reverse(), this);
    if (color.isValid()) {
        MapSettings::Instance().set_lane_color_reverse(color);
        UpdateColorButtons();
    }
}

void SettingsDialog::OnSelectionColorClicked() {
    QColor color = QColorDialog::getColor(MapSettings::Instance().selection_color(), this);
    if (color.isValid()) {
        MapSettings::Instance().set_selection_color(color);
        UpdateColorButtons();
    }
}

void SettingsDialog::OnJunctionColorClicked() {
    QColor color = QColorDialog::getColor(MapSettings::Instance().junction_color(), this);
    if (color.isValid()) {
        MapSettings::Instance().set_junction_color(color);
        UpdateColorButtons();
    }
}

void SettingsDialog::OnAccepted() {
    MapSettings::Instance().Save();
    emit SettingsChanged();
    accept();
}

void SettingsDialog::OnApplyClicked() {
    // 应用按钮：保存设置并立即生效，但不关闭对话框
    MapSettings::Instance().Save();
    emit SettingsChanged();
}

void SettingsDialog::closeEvent(QCloseEvent* event) {
    // 关闭时自动保存设置
    MapSettings::Instance().Save();
    emit SettingsChanged();
    event->accept();
}

}  // namespace display
