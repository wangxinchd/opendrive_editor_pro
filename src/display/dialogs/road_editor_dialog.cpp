#include "road_editor_dialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>

namespace display {

RoadEditorDialog::RoadEditorDialog(QWidget* parent)
    : QDialog(parent),
      mode_(Mode::CREATE),
      road_id_edit_(nullptr),
      road_name_edit_(nullptr),
      length_spin_(nullptr),
      start_x_spin_(nullptr),
      start_y_spin_(nullptr),
      start_hdg_spin_(nullptr),
      button_box_(nullptr) {
    setWindowTitle(tr("道路编辑器"));
    createUI();
}

RoadEditorDialog::~RoadEditorDialog() = default;

void RoadEditorDialog::SetMode(Mode mode) {
    mode_ = mode;
    setWindowTitle(mode == Mode::CREATE ? tr("新建道路") : tr("编辑道路"));
}

void RoadEditorDialog::SetRoad(const map_base::Road& road) {
    road_id_edit_->setText(QString::fromStdString(road.id()));
    road_id_edit_->setEnabled(false);  // 不能修改ID
    road_name_edit_->setText(QString::fromStdString(road.name()));
    length_spin_->setValue(road.length());
    // 获取起点坐标
    if (road.plan_view().num_geometries() > 0) {
        const auto* geom = road.plan_view().get_geometry(0);
        if (geom) {
            start_x_spin_->setValue(geom->x());
            start_y_spin_->setValue(geom->y());
            start_hdg_spin_->setValue(geom->heading());
        }
    }
}

QString RoadEditorDialog::GetRoadId() const {
    return road_id_edit_->text();
}

QString RoadEditorDialog::GetRoadName() const {
    return road_name_edit_->text();
}

double RoadEditorDialog::GetRoadLength() const {
    return length_spin_->value();
}

double RoadEditorDialog::GetStartX() const {
    return start_x_spin_->value();
}

double RoadEditorDialog::GetStartY() const {
    return start_y_spin_->value();
}

double RoadEditorDialog::GetStartHeading() const {
    return start_hdg_spin_->value();
}

void RoadEditorDialog::onAccepted() {
    if (validateInput()) {
        // 发射道路创建信号
        emit RoadCreated(
            road_id_edit_->text(),
            road_name_edit_->text(),
            length_spin_->value(),
            start_x_spin_->value(),
            start_y_spin_->value(),
            start_hdg_spin_->value()
        );
        accept();
    }
}

bool RoadEditorDialog::validateInput() {
    if (road_id_edit_->text().isEmpty()) {
        QMessageBox::warning(this, tr("验证错误"), tr("道路ID不能为空"));
        return false;
    }
    if (length_spin_->value() <= 0) {
        QMessageBox::warning(this, tr("验证错误"), tr("道路长度必须大于0"));
        return false;
    }
    return true;
}

void RoadEditorDialog::createUI() {
    QVBoxLayout* main_layout = new QVBoxLayout(this);

    QFormLayout* form_layout = new QFormLayout();

    road_id_edit_ = new QLineEdit(this);
    road_name_edit_ = new QLineEdit(this);
    length_spin_ = new QDoubleSpinBox(this);
    length_spin_->setRange(0.1, 100000.0);
    length_spin_->setValue(100.0);

    start_x_spin_ = new QDoubleSpinBox(this);
    start_x_spin_->setRange(-1000000.0, 1000000.0);
    start_x_spin_->setValue(0.0);

    start_y_spin_ = new QDoubleSpinBox(this);
    start_y_spin_->setRange(-1000000.0, 1000000.0);
    start_y_spin_->setValue(0.0);

    start_hdg_spin_ = new QDoubleSpinBox(this);
    start_hdg_spin_->setRange(-3.14159, 3.14159);
    start_hdg_spin_->setValue(0.0);

    form_layout->addRow(tr("道路ID:"), road_id_edit_);
    form_layout->addRow(tr("道路名称:"), road_name_edit_);
    form_layout->addRow(tr("长度(m):"), length_spin_);
    form_layout->addRow(tr("起点X:"), start_x_spin_);
    form_layout->addRow(tr("起点Y:"), start_y_spin_);
    form_layout->addRow(tr("起点航向(rad):"), start_hdg_spin_);

    main_layout->addLayout(form_layout);

    button_box_ = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    main_layout->addWidget(button_box_);

    connect(button_box_, &QDialogButtonBox::accepted, this, &RoadEditorDialog::onAccepted);
    connect(button_box_, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

}  // namespace display
