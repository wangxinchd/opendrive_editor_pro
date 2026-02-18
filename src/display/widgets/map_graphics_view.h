#pragma once

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsItemGroup>
#include <QWheelEvent>
#include <QMouseEvent>

#include "map_base/open_drive_map.h"
#include "map_base/lane/road.h"
#include "map_base/geometry/geometry.h"

namespace display {

/**
 * @brief 地图图形视图
 *
 * 用于渲染和交互编辑OpenDRIVE地图的视图组件。
 */
class MapGraphicsView : public QGraphicsView {
    Q_OBJECT

public:
    explicit MapGraphicsView(QWidget* parent = nullptr);
    ~MapGraphicsView();

    /**
     * @brief 设置地图
     * @param map 地图指针
     */
    void SetMap(const map_base::OpenDriveMap* map);

    /**
     * @brief 刷新显示
     */
    void Refresh();

    /**
     * @brief 缩放到适应窗口
     */
    void ZoomToFit();

    /**
     * @brief 设置缩放比例
     * @param factor 缩放因子
     */
    void SetZoom(double factor);

    /**
     * @brief 获取当前缩放比例
     * @return 缩放比例
     */
    double GetZoom() const { return zoom_factor_; }

signals:
    /**
     * @brief 道路选择信号
     * @param road_id 道路ID
     */
    void RoadSelected(const QString& road_id);

    /**
     * @brief 几何元素选择信号
     * @param road_id 道路ID
     * @param geometry_index 几何元素索引
     */
    void GeometrySelected(const QString& road_id, int geometry_index);

protected:
    /**
     * @brief 鼠标滚轮事件（缩放）
     */
    void wheelEvent(QWheelEvent* event) override;

    /**
     * @brief 鼠标按下事件
     */
    void mousePressEvent(QMouseEvent* event) override;

    /**
     * @brief 鼠标移动事件
     */
    void mouseMoveEvent(QMouseEvent* event) override;

    /**
     * @brief 鼠标释放事件
     */
    void mouseReleaseEvent(QMouseEvent* event) override;

private:
    /**
     * @brief 绘制道路
     * @param road 道路
     * @param group 图元组
     */
    void drawRoad(const map_base::Road& road, QGraphicsItemGroup* group);

    /**
     * @brief 绘制几何元素
     * @param geometry 几何元素
     * @param group 图元组
     */
    void drawGeometry(const map_base::Geometry& geometry, QGraphicsItemGroup* group, const QPen& pen);

    /**
     * @brief 绘制车道
     * @param road 道路
     * @param group 图元组
     */
    void drawLanes(const map_base::Road& road, QGraphicsItemGroup* group);

    /**
     * @brief 绘制标尺
     */
    void drawRuler();

    /**
     * @brief 更新场景范围
     */
    void updateSceneRect();

    const map_base::OpenDriveMap* map_ = nullptr;
    QGraphicsScene* scene_ = nullptr;
    QGraphicsItemGroup* road_group_ = nullptr;
    QGraphicsItemGroup* lane_group_ = nullptr;
    QGraphicsItemGroup* highlight_group_ = nullptr;

    double zoom_factor_ = 1.0;
    bool is_panning_ = false;
    QPoint last_mouse_pos_;
};

}  // namespace display

