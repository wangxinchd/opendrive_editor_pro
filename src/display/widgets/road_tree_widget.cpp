#include "road_tree_widget.h"

#include <QHeaderView>
#include <QMouseEvent>

#include "map_base/open_drive_map.h"

namespace display {

RoadTreeWidget::RoadTreeWidget(QWidget* parent)
    : QTreeWidget(parent) {
    setHeaderLabel(tr("地图结构"));

    // 设置列
    setColumnCount(2);
    QStringList headers;
    headers << tr("名称") << tr("类型");
    setHeaderLabels(headers);

    // 设置属性
    setAnimated(true);
    setIndentation(20);
    setSortingEnabled(false);

    // 连接信号
    connect(this, &RoadTreeWidget::itemSelectionChanged,
            this, &RoadTreeWidget::OnSelectionChanged);
}

void RoadTreeWidget::SetMapEditor(std::shared_ptr<editor::MapEditor> editor) {
    map_editor_ = editor;
    Refresh();
}

void RoadTreeWidget::Refresh() {
    clear();
    BuildTree();
    expandAll();
}

void RoadTreeWidget::BuildTree() {
    if (!map_editor_ || !map_editor_->HasMap()) {
        return;
    }

    auto map = map_editor_->GetMap();
    if (!map) {
        return;
    }

    // 添加道路
    for (size_t i = 0; i < map->num_roads(); ++i) {
        const auto* road = map->get_road(i);
        if (road) {
            auto* road_item = new QTreeWidgetItem(this);
            road_item->setText(0, QString::fromStdString(road->name().empty() ? road->id() : road->name()));
            road_item->setText(1, tr("道路"));
            road_item->setData(0, Qt::UserRole, QString::fromStdString(road->id()));
            road_item->setData(1, Qt::UserRole, static_cast<int>(editor::SelectableType::ROAD));

            BuildRoadTree(road, road_item);
        }
    }
}

void RoadTreeWidget::BuildRoadTree(const map_base::Road* road, QTreeWidgetItem* parent_item) {
    if (!road || !parent_item) {
        return;
    }

    // 添加车道段
    for (size_t i = 0; i < road->num_lane_sections(); ++i) {
        const auto* section = road->get_lane_section(i);
        if (!section) continue;

        auto* section_item = new QTreeWidgetItem(parent_item);
        section_item->setText(0, tr("车道段 %1").arg(i));
        section_item->setText(1, tr("LaneSection"));
        section_item->setData(0, Qt::UserRole, QString::fromStdString(road->id()));
        section_item->setData(1, Qt::UserRole, static_cast<int>(editor::SelectableType::LANE_SECTION));
        section_item->setData(2, Qt::UserRole, static_cast<int>(i));

        // 添加车道
        for (const auto& lane : section->lanes()) {
            if (!lane) continue;

            auto* lane_item = new QTreeWidgetItem(section_item);
            QString lane_type;
            switch (lane->type()) {
                case map_base::LaneType::kDriving: lane_type = tr("行驶"); break;
                case map_base::LaneType::kStop: lane_type = tr("停车"); break;
                case map_base::LaneType::kShoulder: lane_type = tr("路肩"); break;
                case map_base::LaneType::kBorder: lane_type = tr("边界"); break;
                case map_base::LaneType::kRestricted: lane_type = tr("限制"); break;
                default: lane_type = tr("未知"); break;
            }
            lane_item->setText(0, tr("车道 %1 (%2)").arg(lane->id()).arg(lane_type));
            lane_item->setText(1, tr("Lane"));
            lane_item->setData(0, Qt::UserRole, QString::fromStdString(road->id()));
            lane_item->setData(1, Qt::UserRole, static_cast<int>(editor::SelectableType::LANE));
            lane_item->setData(2, Qt::UserRole, static_cast<int>(i));
            lane_item->setData(3, Qt::UserRole, lane->id());
        }
    }
}

void RoadTreeWidget::mouseDoubleClickEvent(QMouseEvent* event) {
    QTreeWidget::mouseDoubleClickEvent(event);

    auto* item = currentItem();
    if (!item) return;

    editor::Selection selection;
    selection.road_id = item->data(0, Qt::UserRole).toString().toStdString();
    selection.type = static_cast<editor::SelectableType>(item->data(1, Qt::UserRole).toInt());
    selection.lane_section_index = item->data(2, Qt::UserRole).toInt();
    selection.lane_id = item->data(3, Qt::UserRole).toInt();

    emit ItemDoubleClicked(selection);
}

void RoadTreeWidget::OnSelectionChanged() {
    auto* item = currentItem();
    if (!item) return;

    editor::Selection selection;
    selection.road_id = item->data(0, Qt::UserRole).toString().toStdString();
    selection.type = static_cast<editor::SelectableType>(item->data(1, Qt::UserRole).toInt());
    selection.lane_section_index = item->data(2, Qt::UserRole).toInt();
    selection.lane_id = item->data(3, Qt::UserRole).toInt();

    emit ItemSelected(selection);
}

}  // namespace display

