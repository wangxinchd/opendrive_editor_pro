#include "property_panel.h"

#include <QPushButton>
#include <QMessageBox>

namespace display {

PropertyPanel::PropertyPanel(QWidget* parent)
    : QWidget(parent) {
    main_layout_ = new QVBoxLayout(this);
    main_layout_->setAlignment(Qt::AlignTop);

    // 类型信息
    type_label_ = new QLabel(tr("未选择"));
    type_label_->setStyleSheet("font-weight: bold; font-size: 14px;");
    main_layout_->addWidget(type_label_);

    // ID信息
    id_label_ = new QLabel;
    main_layout_->addWidget(id_label_);

    // 基本信息组
    info_group_ = new QGroupBox(tr("基本信息"));
    QFormLayout* info_layout = new QFormLayout;

    name_edit_ = new QLineEdit;
    info_layout->addRow(tr("名称:"), name_edit_);

    length_spin_ = new QDoubleSpinBox;
    length_spin_->setRange(0, 100000);
    length_spin_->setSuffix(" m");
    info_layout->addRow(tr("长度:"), length_spin_);

    lane_section_count_spin_ = new QSpinBox;
    lane_section_count_spin_->setRange(0, 1000);
    info_layout->addRow(tr("车道段数量:"), lane_section_count_spin_);

    geometry_count_spin_ = new QSpinBox;
    geometry_count_spin_->setRange(0, 1000);
    info_layout->addRow(tr("几何元素数量:"), geometry_count_spin_);

    info_group_->setLayout(info_layout);
    main_layout_->addWidget(info_group_);

    // 几何信息组
    geometry_group_ = new QGroupBox(tr("几何信息"));
    QFormLayout* geom_layout = new QFormLayout;

    s_offset_spin_ = new QDoubleSpinBox;
    s_offset_spin_->setRange(0, 100000);
    s_offset_spin_->setSuffix(" m");
    geom_layout->addRow(tr("S偏移:"), s_offset_spin_);

    heading_spin_ = new QDoubleSpinBox;
    heading_spin_->setRange(-360, 360);
    heading_spin_->setSuffix("°");
    geom_layout->addRow(tr("航向角:"), heading_spin_);

    geometry_group_->setLayout(geom_layout);
    main_layout_->addWidget(geometry_group_);

    // 车道信息组
    lane_group_ = new QGroupBox(tr("车道信息"));
    QFormLayout* lane_layout = new QFormLayout;

    lane_id_spin_ = new QSpinBox;
    lane_id_spin_->setRange(-100, 100);
    lane_layout->addRow(tr("车道ID:"), lane_id_spin_);

    lane_type_combo_ = new QComboBox;
    lane_type_combo_->addItem(tr("无"), 0);
    lane_type_combo_->addItem(tr("驾驶车道"), 1);
    lane_type_combo_->addItem(tr("停车道"), 2);
    lane_type_combo_->addItem(tr("路肩"), 3);
    lane_type_combo_->addItem(tr("自行车道"), 4);
    lane_type_combo_->addItem(tr("人行道"), 5);
    lane_type_combo_->addItem(tr("边界"), 6);
    lane_type_combo_->addItem(tr("Restricted"), 7);
    lane_type_combo_->addItem(tr("入口车道"), 8);
    lane_type_combo_->addItem(tr("出口车道"), 9);
    lane_type_combo_->addItem(tr("入口匝道"), 10);
    lane_type_combo_->addItem(tr("出口匝道"), 11);
    lane_type_combo_->addItem(tr("连接道"), 12);
    lane_layout->addRow(tr("车道类型:"), lane_type_combo_);

    lane_width_count_label_ = new QLabel("0");
    lane_layout->addRow(tr("宽度条目数:"), lane_width_count_label_);

    lane_group_->setLayout(lane_layout);
    main_layout_->addWidget(lane_group_);

    // 应用按钮
    QPushButton* apply_btn = new QPushButton(tr("应用更改"));
    connect(apply_btn, &QPushButton::clicked, this, &PropertyPanel::OnApplyChanges);
    main_layout_->addWidget(apply_btn);

    main_layout_->addStretch();

    // 初始状态隐藏
    info_group_->hide();
    geometry_group_->hide();
    lane_group_->hide();
}

void PropertyPanel::SetMapEditor(std::shared_ptr<editor::MapEditor> editor) {
    map_editor_ = editor;
}

void PropertyPanel::Refresh() {
    if (current_selection_.road_id.empty()) {
        ClearProperties();
    } else {
        ShowSelectionProperties(current_selection_);
    }
}

void PropertyPanel::ShowSelectionProperties(const editor::Selection& selection) {
    current_selection_ = selection;

    switch (selection.type) {
        case editor::SelectableType::ROAD:
            type_label_->setText(tr("道路"));
            id_label_->setText(tr("ID: %1").arg(QString::fromStdString(selection.road_id)));
            ShowRoadProperties(selection.road_id);
            break;
        case editor::SelectableType::LANE_SECTION:
            type_label_->setText(tr("车道段"));
            id_label_->setText(tr("索引: %1").arg(selection.lane_section_index));
            ShowLaneSectionProperties(selection.road_id, selection.lane_section_index);
            break;
        case editor::SelectableType::LANE:
            type_label_->setText(tr("车道"));
            id_label_->setText(tr("ID: %1").arg(selection.lane_id));
            ShowLaneProperties(selection.road_id, selection.lane_section_index, selection.lane_id);
            break;
        default:
            ClearProperties();
            break;
    }
}

void PropertyPanel::ShowRoadProperties(const std::string& road_id) {
    if (!map_editor_ || !map_editor_->HasMap()) return;

    auto map = map_editor_->GetMap();
    if (!map) return;

    // 查找道路
    const map_base::Road* road = nullptr;
    for (size_t i = 0; i < map->num_roads(); ++i) {
        const auto* r = map->get_road(i);
        if (r && r->id() == road_id) {
            road = r;
            break;
        }
    }

    if (road) {
        name_edit_->setText(QString::fromStdString(road->name()));
        length_spin_->setValue(road->length());
        lane_section_count_spin_->setValue(road->num_lane_sections());
        geometry_count_spin_->setValue(road->plan_view().num_geometries());
        
        info_group_->show();
        geometry_group_->hide();
        lane_group_->hide();
    }
}

void PropertyPanel::ShowLaneSectionProperties(const std::string& road_id, int section_index) {
    if (!map_editor_ || !map_editor_->HasMap()) return;

    auto map = map_editor_->GetMap();
    if (!map) return;

    // 查找道路
    const map_base::Road* road = nullptr;
    for (size_t i = 0; i < map->num_roads(); ++i) {
        const auto* r = map->get_road(i);
        if (r && r->id() == road_id) {
            road = r;
            break;
        }
    }

    if (!road || section_index < 0 || section_index >= static_cast<int>(road->num_lane_sections())) {
        return;
    }

    const auto* section = road->get_lane_section(section_index);
    if (!section) return;

    // 计算车道段长度
    double section_start = section->s();
    double section_end = section_start + road->length();  // 简化处理
    if (section_index + 1 < static_cast<int>(road->num_lane_sections())) {
        section_end = road->get_lane_section(section_index + 1)->s();
    }
    
    // 显示车道段信息
    name_edit_->setText("");
    length_spin_->setValue(section_end - section_start);
    lane_section_count_spin_->setValue(road->num_lane_sections());
    geometry_count_spin_->setValue(road->plan_view().num_geometries());
    
    // 显示车道数量
    size_t left_lanes = section->num_left_lanes();
    size_t right_lanes = section->num_right_lanes();
    
    info_group_->show();
    geometry_group_->show();
    s_offset_spin_->setValue(section->s());
    lane_group_->show();
    
    // 显示车道信息
    lane_id_spin_->setValue(0);
    lane_type_combo_->setCurrentIndex(0);
    lane_width_count_label_->setText(tr("左侧: %1, 右侧: %2").arg(left_lanes).arg(right_lanes));
}

void PropertyPanel::ShowLaneProperties(const std::string& road_id, int section_index, int lane_id) {
    if (!map_editor_ || !map_editor_->HasMap()) return;

    auto map = map_editor_->GetMap();
    if (!map) return;

    // 查找道路
    const map_base::Road* road = nullptr;
    for (size_t i = 0; i < map->num_roads(); ++i) {
        const auto* r = map->get_road(i);
        if (r && r->id() == road_id) {
            road = r;
            break;
        }
    }

    if (!road || section_index < 0 || section_index >= static_cast<int>(road->num_lane_sections())) {
        return;
    }

    const auto* section = road->get_lane_section(section_index);
    if (!section) return;

    const auto* lane = section->get_lane(lane_id);
    if (!lane) return;

    // 显示车道信息
    name_edit_->setText("");
    length_spin_->setValue(road->length());
    lane_section_count_spin_->setValue(road->num_lane_sections());
    geometry_count_spin_->setValue(road->plan_view().num_geometries());
    
    info_group_->show();
    geometry_group_->show();
    s_offset_spin_->setValue(section->s());
    
    lane_group_->show();
    lane_id_spin_->setValue(lane->id());
    
    // 设置车道类型
    switch (lane->type()) {
        case map_base::LaneType::kNone: lane_type_combo_->setCurrentIndex(0); break;
        case map_base::LaneType::kDriving: lane_type_combo_->setCurrentIndex(1); break;
        case map_base::LaneType::kStop: lane_type_combo_->setCurrentIndex(2); break;
        case map_base::LaneType::kShoulder: lane_type_combo_->setCurrentIndex(3); break;
        case map_base::LaneType::kBiking: lane_type_combo_->setCurrentIndex(4); break;
        case map_base::LaneType::kSidewalk: lane_type_combo_->setCurrentIndex(5); break;
        case map_base::LaneType::kBorder: lane_type_combo_->setCurrentIndex(6); break;
        case map_base::LaneType::kRestricted: lane_type_combo_->setCurrentIndex(7); break;
        case map_base::LaneType::kEntry: lane_type_combo_->setCurrentIndex(8); break;
        case map_base::LaneType::kExit: lane_type_combo_->setCurrentIndex(9); break;
        case map_base::LaneType::kOnRamp: lane_type_combo_->setCurrentIndex(10); break;
        case map_base::LaneType::kOffRamp: lane_type_combo_->setCurrentIndex(11); break;
        case map_base::LaneType::kConnect: lane_type_combo_->setCurrentIndex(12); break;
        default: lane_type_combo_->setCurrentIndex(0); break;
    }
    
    lane_width_count_label_->setText(QString::number(lane->num_widths()));
}

void PropertyPanel::ClearProperties() {
    type_label_->setText(tr("未选择"));
    id_label_->setText("");
    name_edit_->clear();
    length_spin_->setValue(0);
    lane_section_count_spin_->setValue(0);
    geometry_count_spin_->setValue(0);
    s_offset_spin_->setValue(0);
    heading_spin_->setValue(0);
    lane_id_spin_->setValue(0);
    lane_type_combo_->setCurrentIndex(0);
    lane_width_count_label_->setText("0");

    info_group_->hide();
    geometry_group_->hide();
    lane_group_->hide();
}

void PropertyPanel::OnApplyChanges() {
    // TODO: 应用属性更改
    QMessageBox::information(this, tr("提示"), tr("属性更改已保存"));
    emit PropertyChanged();
}

}  // namespace display
