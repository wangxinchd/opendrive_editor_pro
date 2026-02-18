#include "lane_editor_dialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>

#include "map_base/lane/lane.h"

namespace display {

LaneEditorDialog::LaneEditorDialog(QWidget* parent)
    : QDialog(parent),
      mode_(Mode::CREATE),
      original_lane_id_(0),
      lane_id_spin_(nullptr),
      lane_type_combo_(nullptr),
      width_a_spin_(nullptr),
      width_b_spin_(nullptr),
      width_c_spin_(nullptr),
      width_d_spin_(nullptr),
      button_box_(nullptr) {
    setWindowTitle(tr("车道编辑器"));
    createUI();
}

LaneEditorDialog::~LaneEditorDialog() = default;

void LaneEditorDialog::SetMode(Mode mode) {
    mode_ = mode;
    setWindowTitle(mode == Mode::CREATE ? tr("新建车道") : tr("编辑车道"));
}

void LaneEditorDialog::SetLane(const map_base::Lane& lane) {
    lane_id_spin_->setValue(lane.id());
    lane_id_spin_->setEnabled(false);  // 不能修改ID

    // 车道类型
    QString type_str;
    switch (lane.type()) {
        case map_base::LaneType::kDriving: type_str = "driving"; break;
        case map_base::LaneType::kStop: type_str = "stop"; break;
        case map_base::LaneType::kShoulder: type_str = "shoulder"; break;
        case map_base::LaneType::kBiking: type_str = "biking"; break;
        case map_base::LaneType::kSidewalk: type_str = "sidewalk"; break;
        case map_base::LaneType::kBorder: type_str = "border"; break;
        case map_base::LaneType::kRestricted: type_str = "restricted"; break;
        default: type_str = "driving"; break;
    }
    lane_type_combo_->setCurrentText(type_str);

    // 车道宽度
    if (lane.num_widths() > 0) {
        const auto* width = lane.get_width(0);
        if (width) {
            width_a_spin_->setValue(width->a());
            width_b_spin_->setValue(width->b());
            width_c_spin_->setValue(width->c());
            width_d_spin_->setValue(width->d());
        }
    }
}

int LaneEditorDialog::GetLaneId() const {
    return lane_id_spin_->value();
}

QString LaneEditorDialog::GetLaneType() const {
    return lane_type_combo_->currentText();
}

double LaneEditorDialog::GetWidthA() const {
    return width_a_spin_->value();
}

double LaneEditorDialog::GetWidthB() const {
    return width_b_spin_->value();
}

double LaneEditorDialog::GetWidthC() const {
    return width_c_spin_->value();
}

double LaneEditorDialog::GetWidthD() const {
    return width_d_spin_->value();
}

void LaneEditorDialog::onAccepted() {
    if (validateInput()) {
        accept();
    }
}

bool LaneEditorDialog::validateInput() {
    return true;
}

void LaneEditorDialog::createUI() {
    QVBoxLayout* main_layout = new QVBoxLayout(this);

    QFormLayout* form_layout = new QFormLayout();

    lane_id_spin_ = new QSpinBox(this);
    lane_id_spin_->setRange(-100, 100);
    lane_id_spin_->setValue(0);

    lane_type_combo_ = new QComboBox(this);
    lane_type_combo_->addItems({"driving", "stop", "shoulder", "biking",
                                "sidewalk", "border", "restricted", "none"});

    width_a_spin_ = new QDoubleSpinBox(this);
    width_a_spin_->setRange(-1000.0, 1000.0);
    width_a_spin_->setValue(3.5);

    width_b_spin_ = new QDoubleSpinBox(this);
    width_b_spin_->setRange(-1000.0, 1000.0);
    width_b_spin_->setValue(0.0);

    width_c_spin_ = new QDoubleSpinBox(this);
    width_c_spin_->setRange(-1000.0, 1000.0);
    width_c_spin_->setValue(0.0);

    width_d_spin_ = new QDoubleSpinBox(this);
    width_d_spin_->setRange(-1000.0, 1000.0);
    width_d_spin_->setValue(0.0);

    form_layout->addRow(tr("车道ID:"), lane_id_spin_);
    form_layout->addRow(tr("车道类型:"), lane_type_combo_);
    form_layout->addRow(tr("宽度a:"), width_a_spin_);
    form_layout->addRow(tr("宽度b:"), width_b_spin_);
    form_layout->addRow(tr("宽度c:"), width_c_spin_);
    form_layout->addRow(tr("宽度d:"), width_d_spin_);

    main_layout->addLayout(form_layout);

    button_box_ = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    main_layout->addWidget(button_box_);

    connect(button_box_, &QDialogButtonBox::accepted, this, &LaneEditorDialog::onAccepted);
    connect(button_box_, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

}  // namespace display

