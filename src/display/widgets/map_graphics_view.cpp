#include "map_graphics_view.h"

#include <cmath>
#include <QGraphicsEllipseItem>
#include <QGraphicsLineItem>
#include <QPen>
#include <QBrush>

#include "map_base/geometry/line.h"
#include "map_base/geometry/arc.h"
#include "map_base/geometry/spiral.h"
#include "map_base/geometry/param_poly3.h"
#include "map_base/lane/lane.h"
#include "map_base/lane/lane_section.h"

namespace display {

MapGraphicsView::MapGraphicsView(QWidget* parent)
    : QGraphicsView(parent),
      map_(nullptr),
      scene_(nullptr),
      road_group_(nullptr),
      lane_group_(nullptr),
      highlight_group_(nullptr),
      zoom_factor_(1.0),
      is_panning_(false) {
    // 创建场景
    scene_ = new QGraphicsScene(this);
    setScene(scene_);

    // 设置渲染属性
    setRenderHint(QPainter::Antialiasing);
    setDragMode(QGraphicsView::ScrollHandDrag);
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setResizeAnchor(QGraphicsView::AnchorUnderMouse);

    // 设置背景
    setBackgroundBrush(QBrush(QColor(240, 240, 240)));

    // 创建图元组
    road_group_ = new QGraphicsItemGroup();
    lane_group_ = new QGraphicsItemGroup();
    highlight_group_ = new QGraphicsItemGroup();
    scene_->addItem(road_group_);
    scene_->addItem(lane_group_);
    scene_->addItem(highlight_group_);

    // 设置场景范围
    scene_->setSceneRect(-10000, -10000, 20000, 20000);
}

MapGraphicsView::~MapGraphicsView() = default;

void MapGraphicsView::SetMap(const map_base::OpenDriveMap* map) {
    map_ = map;
    Refresh();
}

void MapGraphicsView::Refresh() {
    // 清除旧图元
    QList<QGraphicsItem*> road_items = road_group_->childItems();
    for (auto* item : road_items) {
        road_group_->removeFromGroup(item);
        delete item;
    }
    QList<QGraphicsItem*> lane_items = lane_group_->childItems();
    for (auto* item : lane_items) {
        lane_group_->removeFromGroup(item);
        delete item;
    }
    QList<QGraphicsItem*> highlight_items = highlight_group_->childItems();
    for (auto* item : highlight_items) {
        highlight_group_->removeFromGroup(item);
        delete item;
    }

    if (!map_) {
        scene_->update();
        return;
    }

    // 绘制道路
    for (size_t i = 0; i < map_->num_roads(); ++i) {
        const auto* road = map_->get_road(i);
        if (road) {
            drawRoad(*road, road_group_);
            drawLanes(*road, lane_group_);
        }
    }

    // 绘制标尺
    drawRuler();

    // 更新场景范围
    updateSceneRect();

    scene_->update();
}

void MapGraphicsView::ZoomToFit() {
    if (!scene_->items().isEmpty()) {
        fitInView(scene_->itemsBoundingRect(), Qt::KeepAspectRatio);
    }
}

void MapGraphicsView::SetZoom(double factor) {
    zoom_factor_ = factor;
    resetTransform();
    scale(zoom_factor_, zoom_factor_);
}

void MapGraphicsView::wheelEvent(QWheelEvent* event) {
    // 缩放
    double scale_factor = 1.15;
    if (event->angleDelta().y() > 0) {
        zoom_factor_ *= scale_factor;
        scale(scale_factor, scale_factor);
    } else {
        zoom_factor_ /= scale_factor;
        scale(1.0 / scale_factor, 1.0 / scale_factor);
    }
}

void MapGraphicsView::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::MiddleButton) {
        is_panning_ = true;
        last_mouse_pos_ = event->pos();
        setCursor(Qt::ClosedHandCursor);
    } else {
        QGraphicsView::mousePressEvent(event);
    }
}

void MapGraphicsView::mouseMoveEvent(QMouseEvent* event) {
    if (is_panning_) {
        QPointF delta = event->pos() - last_mouse_pos_;
        translate(delta.x(), delta.y());
        last_mouse_pos_ = event->pos();
    } else {
        QGraphicsView::mouseMoveEvent(event);
    }
}

void MapGraphicsView::mouseReleaseEvent(QMouseEvent* event) {
    if (event->button() == Qt::MiddleButton) {
        is_panning_ = false;
        setCursor(Qt::ArrowCursor);
    } else {
        QGraphicsView::mouseReleaseEvent(event);
    }
}

void MapGraphicsView::drawRoad(const map_base::Road& road, QGraphicsItemGroup* group) {
    const auto& plan_view = road.plan_view();

    QPen pen(Qt::blue);
    pen.setWidthF(2.0);

    // 绘制几何元素
    for (size_t i = 0; i < plan_view.num_geometries(); ++i) {
        const auto* geometry = plan_view.get_geometry(i);
        if (geometry) {
            drawGeometry(*geometry, group, pen);
        }
    }
}

void MapGraphicsView::drawGeometry(const map_base::Geometry& geometry, QGraphicsItemGroup* group, const QPen& pen) {
    // 采样点
    const int num_points = 100;
    double step = geometry.length() / num_points;

    QPolygonF polygon;
    for (int i = 0; i <= num_points; ++i) {
        double s = i * step;
        auto point = geometry.get_point_at(s);
        polygon.append(QPointF(point.x(), point.y()));
    }

    if (polygon.size() >= 2) {
        auto line_item = scene_->addPolygon(polygon, pen);
        group->addToGroup(line_item);
    }
}

void MapGraphicsView::drawLanes(const map_base::Road& road, QGraphicsItemGroup* group) {
    QPen lane_pen(Qt::darkGray);
    lane_pen.setWidthF(1.0);

    const auto& plan_view = road.plan_view();

    // 遍历车道段
    for (size_t si = 0; si < road.num_lane_sections(); ++si) {
        const auto* section = road.get_lane_section(si);
        if (!section) continue;

        double s_start = section->s();
        double s_end = (si + 1 < road.num_lane_sections())
                       ? road.get_lane_section(si + 1)->s()
                       : road.length();

        // 绘制左侧车道边界
        for (const auto& lane : section->lanes()) {
            if (!lane || lane->id() >= 0) continue;  // 只处理左侧车道

            QPolygonF left_line;
            QPolygonF right_line;

            const int num_points = 50;
            for (int i = 0; i <= num_points; ++i) {
                double s = s_start + (s_end - s_start) * i / num_points;
                auto point = plan_view.get_point_at(s);
                double hdg = plan_view.get_heading_at(s);

                // 计算车道偏移 (简化处理)
                double offset = 0.0;

                // 计算左右边界
                double lx = point.x() + std::cos(hdg + M_PI / 2) * offset;
                double ly = point.y() + std::sin(hdg + M_PI / 2) * offset;
                double rx = point.x() + std::cos(hdg - M_PI / 2) * offset;
                double ry = point.y() + std::sin(hdg - M_PI / 2) * offset;

                left_line.append(QPointF(lx, ly));
                right_line.append(QPointF(rx, ry));
            }

            if (left_line.size() >= 2) {
                auto left_item = scene_->addPolygon(left_line, lane_pen);
                group->addToGroup(left_item);
            }
            if (right_line.size() >= 2) {
                auto right_item = scene_->addPolygon(right_line, lane_pen);
                group->addToGroup(right_item);
            }
        }
    }
}

void MapGraphicsView::drawRuler() {
    // 绘制简单的网格
    QPen grid_pen(Qt::lightGray);
    grid_pen.setWidthF(0.5);

    const double grid_size = 100.0;  // 100米网格

    for (double x = -10000; x <= 10000; x += grid_size) {
        auto line = scene_->addLine(x, -10000, x, 10000, grid_pen);
        highlight_group_->addToGroup(line);
    }

    for (double y = -10000; y <= 10000; y += grid_size) {
        auto line = scene_->addLine(-10000, y, 10000, y, grid_pen);
        highlight_group_->addToGroup(line);
    }
}

void MapGraphicsView::updateSceneRect() {
    if (!map_ || map_->num_roads() == 0) {
        scene_->setSceneRect(-1000, -1000, 2000, 2000);
        return;
    }

    // 计算边界
    double min_x = std::numeric_limits<double>::max();
    double min_y = std::numeric_limits<double>::max();
    double max_x = std::numeric_limits<double>::lowest();
    double max_y = std::numeric_limits<double>::lowest();

    for (size_t i = 0; i < map_->num_roads(); ++i) {
        const auto* road = map_->get_road(i);
        if (!road) continue;

        const auto& plan_view = road->plan_view();
        for (size_t j = 0; j < plan_view.num_geometries(); ++j) {
            const auto* geom = plan_view.get_geometry(j);
            if (!geom) continue;

            for (double s = 0; s <= geom->length(); s += geom->length() / 10) {
                auto point = geom->get_point_at(s);
                min_x = std::min(min_x, point.x());
                min_y = std::min(min_y, point.y());
                max_x = std::max(max_x, point.x());
                max_y = std::max(max_y, point.y());
            }
        }
    }

    // 添加边距
    double margin = 100.0;
    scene_->setSceneRect(min_x - margin, min_y - margin,
                         (max_x - min_x) + 2 * margin,
                         (max_y - min_y) + 2 * margin);
}

}  // namespace display
