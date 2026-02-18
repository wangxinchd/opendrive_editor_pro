#include "map_view.h"

#include <cmath>
#include <QPainterPath>
#include <QDebug>

#include "settings/map_settings.h"

namespace display {

MapView::MapView(QWidget* parent)
    : QWidget(parent) {
    setBackgroundRole(QPalette::Window);
    setAutoFillBackground(true);

    // 连接设置更改信号到刷新槽
    connect(&MapSettings::Instance(), &MapSettings::SettingsChanged,
            this, &MapView::Refresh);
}

void MapView::SetMapEditor(std::shared_ptr<editor::MapEditor> editor) {
    map_editor_ = editor;
    Refresh();
}

void MapView::SetTool(EditTool tool) {
    current_tool_ = tool;
}

void MapView::Refresh() {
    update();
}

void MapView::OnMapChanged() {
    Refresh();
}

void MapView::ZoomIn() {
    scale_ *= 1.2;
    update();
}

void MapView::ZoomOut() {
    scale_ /= 1.2;
    update();
}

void MapView::ZoomFit() {
    if (!map_editor_ || !map_editor_->HasMap()) {
        ResetView();
        return;
    }

    auto map = map_editor_->GetMap();
    if (!map || map->num_roads() == 0) {
        ResetView();
        return;
    }

    // 计算地图边界
    double min_x = std::numeric_limits<double>::max();
    double min_y = std::numeric_limits<double>::max();
    double max_x = std::numeric_limits<double>::lowest();
    double max_y = std::numeric_limits<double>::lowest();

    for (size_t i = 0; i < map->num_roads(); ++i) {
        const auto* road = map->get_road(i);
        if (!road) continue;

        const auto& plan_view = road->plan_view();
        for (size_t j = 0; j < plan_view.num_geometries(); ++j) {
            const auto* geom = plan_view.get_geometry(j);
            if (!geom) continue;

            // 采样点
            for (double s = 0; s <= geom->length(); s += geom->length() / 10.0) {
                auto point = geom->get_point_at(s);
                min_x = std::min(min_x, point.x());
                min_y = std::min(min_y, point.y());
                max_x = std::max(max_x, point.x());
                max_y = std::max(max_y, point.y());
            }
        }
    }

    if (min_x == std::numeric_limits<double>::max()) {
        ResetView();
        return;
    }

    // 添加边距
    double margin = 20;
    double map_width = max_x - min_x;
    double map_height = max_y - min_y;

    if (map_width <= 0) map_width = 100;
    if (map_height <= 0) map_height = 100;

    double view_width = width();
    double view_height = height();

    double scale_x = (view_width - 2 * margin) / map_width;
    double scale_y = (view_height - 2 * margin) / map_height;
    scale_ = std::min(scale_x, scale_y);

    // 居中
    offset_ = QPointF(-(min_x + map_width / 2) * scale_ + view_width / 2,
                      -(min_y + map_height / 2) * scale_ + view_height / 2);

    update();
}

void MapView::ResetView() {
    scale_ = 1.0;
    offset_ = QPointF(width() / 2, height() / 2);
    update();
}

void MapView::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // 绘制背景
    painter.fillRect(rect(), MapSettings::Instance().background_color());

    // 绘制网格
    DrawGrid(painter);

    // 绘制道路
    DrawRoads(painter);

    // 绘制道路预览（添加道路时）
    if (is_adding_road_) {
        QPoint start_screen = WorldToScreen(road_start_pos_);
        QPoint end_screen = WorldToScreen(road_current_pos_);

        // 绘制预览线
        QPen preview_pen(Qt::blue, 2, Qt::DashLine);
        painter.setPen(preview_pen);
        painter.drawLine(start_screen, end_screen);

        // 绘制起点和终点标记
        painter.setPen(Qt::NoPen);
        painter.setBrush(Qt::blue);
        painter.drawEllipse(start_screen, 5, 5);
        painter.setBrush(QColor(0, 0, 255, 128));
        painter.drawEllipse(end_screen, 5, 5);

        // 显示长度信息
        double dx = road_current_pos_.x() - road_start_pos_.x();
        double dy = road_current_pos_.y() - road_start_pos_.y();
        double length = std::sqrt(dx * dx + dy * dy);
        QString info = QString("Length: %1 m").arg(length, 0, 'f', 1);
        painter.setPen(Qt::blue);
        painter.drawText(end_screen + QPoint(10, 0), info);
    }

    // 绘制选择
    DrawSelection(painter);
}

void MapView::mousePressEvent(QMouseEvent* event) {
    last_mouse_pos_ = event->pos();

    if (event->button() == Qt::LeftButton) {
        if (current_tool_ == EditTool::PAN) {
            is_panning_ = true;
        } else if (current_tool_ == EditTool::SELECT) {
            // TODO: 实现选择逻辑
        } else if (current_tool_ == EditTool::ADD_ROAD) {
            // 开始添加道路
            is_adding_road_ = true;
            road_start_pos_ = ScreenToWorld(event->pos());
            road_current_pos_ = road_start_pos_;
        }
    } else if (event->button() == Qt::MiddleButton) {
        is_panning_ = true;
    }
}

void MapView::mouseMoveEvent(QMouseEvent* event) {
    if (is_panning_) {
        QPointF delta = event->pos() - last_mouse_pos_;
        offset_ += delta;
        last_mouse_pos_ = event->pos();
        update();
    }

    if (is_adding_road_) {
        // 更新道路终点位置
        road_current_pos_ = ScreenToWorld(event->pos());
        update();
    }

    // 发出鼠标位置信号
    QPoint screen_pos = event->pos();
    map_base::Point2d world_pos = ScreenToWorld(event->pos());
    emit MousePositionChanged(screen_pos, world_pos);
}

void MapView::mouseReleaseEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        if (is_adding_road_) {
            // 完成道路创建
            map_base::Point2d road_end_pos = ScreenToWorld(event->pos());

            // 计算道路长度和角度
            double dx = road_end_pos.x() - road_start_pos_.x();
            double dy = road_end_pos.y() - road_start_pos_.y();
            double length = std::sqrt(dx * dx + dy * dy);

            if (length > 0.1) {  // 最小长度阈值
                // 计算航向 (弧度)
                double heading = std::atan2(dy, dx);

                // 生成道路ID
                static int road_counter = 1;
                QString road_id = QString("road_%1").arg(road_counter++);
                QString road_name = QString("Road %1").arg(road_counter - 1);

                // 发射道路创建信号
                emit RoadCreated(road_id, road_name, length,
                                road_start_pos_.x(), road_start_pos_.y(), heading);
            }

            is_adding_road_ = false;
        }
    }

    if (event->button() == Qt::LeftButton || event->button() == Qt::MiddleButton) {
        is_panning_ = false;
    }
}

void MapView::wheelEvent(QWheelEvent* event) {
    // 缩放
    double factor = (event->angleDelta().y() > 0) ? 1.1 : 0.9;
    scale_ *= factor;
    update();
}

void MapView::DrawGrid(QPainter& painter) {
    if (!MapSettings::Instance().show_grid()) {
        return;
    }

    painter.save();

    // 绘制网格线
    QPen grid_pen(MapSettings::Instance().grid_color());
    grid_pen.setWidthF(0.5);
    painter.setPen(grid_pen);

    int grid_size = static_cast<int>(MapSettings::Instance().grid_spacing() * scale_);
    if (grid_size < 10) grid_size = 10;

    // 绘制垂直线
    for (int x = static_cast<int>(offset_.x()) % grid_size; x < width(); x += grid_size) {
        painter.drawLine(x, 0, x, height());
    }

    // 绘制水平线
    for (int y = static_cast<int>(offset_.y()) % grid_size; y < height(); y += grid_size) {
        painter.drawLine(0, y, width(), y);
    }

    // 绘制坐标轴
    QPen axis_pen(Qt::darkGray);
    axis_pen.setWidthF(1.0);
    painter.setPen(axis_pen);

    // X轴
    if (offset_.y() >= 0 && offset_.y() <= height()) {
        painter.drawLine(0, static_cast<int>(offset_.y()), width(), static_cast<int>(offset_.y()));
    }

    // Y轴
    if (offset_.x() >= 0 && offset_.x() <= width()) {
        painter.drawLine(static_cast<int>(offset_.x()), 0, static_cast<int>(offset_.x()), height());
    }

    painter.restore();
}

void MapView::DrawRoads(QPainter& painter) {
    if (!map_editor_ || !map_editor_->HasMap()) {
        return;
    }

    auto map = map_editor_->GetMap();
    if (!map) return;

    // 绘制每条道路
    for (size_t i = 0; i < map->num_roads(); ++i) {
        const auto* road = map->get_road(i);
        if (road) {
            DrawRoad(painter, *road);
        }
    }
}

void MapView::DrawRoad(QPainter& painter, const map_base::Road& road) {
    const auto& plan_view = road.plan_view();

    if (plan_view.num_geometries() == 0) {
        return;
    }

    painter.save();

    // 绘制道路参考线 - 使用设置中的颜色（如果启用）
    if (MapSettings::Instance().show_reference_line()) {
        QPen road_pen(MapSettings::Instance().reference_line_color(), 2.0);
        painter.setPen(road_pen);

        QPainterPath path;
        bool first_point = true;

        for (size_t i = 0; i < plan_view.num_geometries(); ++i) {
            const auto* geom = plan_view.get_geometry(i);
            if (!geom) continue;

            // 采样绘制
            int num_samples = static_cast<int>(geom->length() / 1.0);  // 每米一个采样点
            if (num_samples < 2) num_samples = 2;

            for (int j = 0; j <= num_samples; ++j) {
                double s = geom->s() + (geom->length() * j / num_samples);
                auto point = geom->get_point_at(s - geom->s());
                auto screen_pos = WorldToScreen(point);

                if (first_point) {
                    path.moveTo(screen_pos);
                    first_point = false;
                } else {
                    path.lineTo(screen_pos);
                }
            }
        }

        painter.drawPath(path);
    }

    // 绘制车道
    DrawLanes(painter, road);

    painter.restore();
}

void MapView::DrawLanes(QPainter& painter, const map_base::Road& road) {
    if (road.num_lane_sections() == 0) {
        return;
    }

    painter.save();

    // 道路边界颜色 - 使用设置中的颜色
    QPen boundary_pen(MapSettings::Instance().lane_boundary_color(), 1.0);
    
    // 车道分隔线颜色 - 使用设置中的颜色
    QPen lane_separator_pen(MapSettings::Instance().lane_boundary_color(), 0.8);
    
    // 车道中心线颜色和线型 - 使用设置中的配置
    QPen center_line_pen(MapSettings::Instance().lane_center_line_color(), 0.5);
    center_line_pen.setStyle(MapSettings::Instance().lane_center_line_style());

    // 遍历所有车道段
    for (size_t si = 0; si < road.num_lane_sections(); ++si) {
        const auto* section = road.get_lane_section(si);
        if (!section) continue;

        double s_start = section->s();
        double s_end = si + 1 < road.num_lane_sections() 
                       ? road.get_lane_section(si + 1)->s() 
                       : road.length();

        // 获取所有车道
        const auto& lanes = section->lanes();
        
        // 遍历每个车道
        for (const auto& lane : lanes) {
            if (!lane) continue;
            
            int lane_id = lane->id();
            if (lane_id == 0) continue;  // 跳过中心车道（参考线）
            
            qDebug() << "Drawing lane id:" << lane_id << "widths:" << lane->num_widths();

            // 计算车道中心线偏移 (laneOffset = width * 0.5)
            // 对于右侧车道(id<0)，偏移是负的；对于左侧车道(id>0)，偏移是正的
            double center_offset = 0.0;
            if (lane->num_widths() > 0) {
                double lane_width = lane->get_width_at(0);
                center_offset = lane_width * 0.5 * (lane_id > 0 ? 1.0 : -1.0);
            }
            
            qDebug() << "  center_offset:" << center_offset;

            // 绘制车道中心线（如果启用）
            if (MapSettings::Instance().show_lane_center_line()) {
                DrawLaneBorderLine(painter, road, s_start, s_end, center_offset, center_offset, center_line_pen);
            }

            // 绘制车道边界线
            double lane_width = 3.5;
            if (lane->num_widths() > 0) {
                lane_width = lane->get_width_at(0);
            }
            
            // 车道左右边界
            // 左侧车道(id>0): 中心线在 t=+width/2，左边界在 t=+width，右边界在 t=0
            // 右侧车道(id<0): 中心线在 t=-width/2，左边界在 t=0，右边界在 t=-width
            double left_boundary, right_boundary;
            if (lane_id > 0) {
                // 左侧车道
                left_boundary = center_offset + lane_width * 0.5;  // t = +width
                right_boundary = center_offset - lane_width * 0.5; // t = 0
            } else {
                // 右侧车道
                left_boundary = center_offset + lane_width * 0.5;  // t = 0
                right_boundary = center_offset - lane_width * 0.5; // t = -width
            }
            
            qDebug() << "  left_boundary:" << left_boundary << "right_boundary:" << right_boundary;
            
            // 绘制车道边界线（如果启用）
            if (MapSettings::Instance().show_lane_boundary()) {
                DrawLaneBorderLine(painter, road, s_start, s_end, left_boundary, left_boundary, lane_separator_pen);
                DrawLaneBorderLine(painter, road, s_start, s_end, right_boundary, right_boundary, lane_separator_pen);
            }
        }
    }

    painter.restore();
}

void MapView::DrawLaneBorderLine(QPainter& painter, const map_base::Road& road, 
                              double s_start, double s_end, double offset_start, double offset_end, 
                              const QPen& pen) {
    const auto& plan_view = road.plan_view();
    
    if (plan_view.num_geometries() == 0) return;

    painter.save();
    painter.setPen(pen);

    QPainterPath path;
    bool first_point = true;

    // 采样绘制
    int num_samples = static_cast<int>((s_end - s_start) / 1.0);
    if (num_samples < 2) num_samples = 2;

    for (int j = 0; j <= num_samples; ++j) {
        double s = s_start + (s_end - s_start) * j / num_samples;
        
        // 找到对应的几何元素
        const map_base::Geometry* geom = nullptr;
        double geom_start_s = 0;
        for (size_t gi = 0; gi < plan_view.num_geometries(); ++gi) {
            const auto* g = plan_view.get_geometry(gi);
            if (g && s >= g->s() && s < g->s() + g->length()) {
                geom = g;
                geom_start_s = g->s();
                break;
            }
        }
        
        if (!geom) continue;
        
        // 计算该点的切线方向（用于计算垂直偏移）
        double local_s = s - geom_start_s;
        auto point = geom->get_point_at(local_s);
        double tangent = geom->get_heading_at(local_s);
        
        // 计算偏移后的位置
        // 垂直于切线方向的单位向量
        double nx = -std::sin(tangent);
        double ny = std::cos(tangent);
        
        // 线性插值偏移量
        double t = static_cast<double>(j) / num_samples;
        double offset = offset_start * (1 - t) + offset_end * t;
        
        double x = point.x() + nx * offset;
        double y = point.y() + ny * offset;
        
        map_base::Point2d world_pos(x, y);
        auto screen_pos = WorldToScreen(world_pos);

        if (first_point) {
            path.moveTo(screen_pos);
            first_point = false;
        } else {
            path.lineTo(screen_pos);
        }
    }

    painter.drawPath(path);
    painter.restore();
}

void MapView::DrawSelection(QPainter& painter) {
    // TODO: 实现选择高亮
    Q_UNUSED(painter);
}

QPoint MapView::WorldToScreen(const map_base::Point2d& world_pos) const {
    return QPoint(
        static_cast<int>(world_pos.x() * scale_ + offset_.x()),
        static_cast<int>(-world_pos.y() * scale_ + offset_.y())  // Y轴反转
    );
}

map_base::Point2d MapView::ScreenToWorld(const QPointF& screen_pos) const {
    return map_base::Point2d(
        (screen_pos.x() - offset_.x()) / scale_,
        -(screen_pos.y() - offset_.y()) / scale_  // Y轴反转
    );
}

}  // namespace display

