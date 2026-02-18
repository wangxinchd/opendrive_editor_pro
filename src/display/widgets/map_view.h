#pragma once

#include <QWidget>
#include <QPainter>
#include <QMouseEvent>
#include <QWheelEvent>

#include "editor/map_editor.h"
#include "map_base/geometry/point2d.h"

namespace display {

/**
 * @brief 工具类型
 */
enum class EditTool {
    SELECT,   // 选择
    PAN,      // 平移
    ZOOM,     // 缩放
    ADD_ROAD, // 添加道路
    ADD_LANE  // 添加车道
};

/**
 * @brief 地图视图控件
 *
 * 用于渲染和交互编辑OpenDRIVE地图
 */
class MapView : public QWidget {
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父窗口
     */
    explicit MapView(QWidget* parent = nullptr);

    /**
     * @brief 设置地图编辑器
     * @param editor 地图编辑器指针
     */
    void SetMapEditor(std::shared_ptr<editor::MapEditor> editor);

    /**
     * @brief 设置当前工具
     * @param tool 工具类型
     */
    void SetTool(EditTool tool);

    /**
     * @brief 刷新视图
     */
    void Refresh();

    /**
     * @brief 放大视图
     */
    void ZoomIn();

    /**
     * @brief 缩小视图
     */
    void ZoomOut();

    /**
     * @brief 适应窗口
     */
    void ZoomFit();

    /**
     * @brief 重置视图
     */
    void ResetView();

public slots:
    /**
     * @brief 地图更改槽函数
     */
    void OnMapChanged();

signals:
    /**
     * @brief 元素选择信号
     * @param selection 选择信息
     */
    void ElementSelected(const editor::Selection& selection);

    /**
     * @brief 地图更改信号
     */
    void MapChanged();

    /**
     * @brief 鼠标位置更新信号
     * @param screen_pos 屏幕坐标(相对于MapView)
     * @param world_pos 世界坐标(地图坐标)
     */
    void MousePositionChanged(const QPoint& screen_pos, const map_base::Point2d& world_pos);

    /**
     * @brief 道路创建信号
     * @param road_id 道路ID
     * @param name 名称
     * @param length 长度
     * @param x 起点X
     * @param y 起点Y
     * @param heading 航向
     */
    void RoadCreated(const QString& road_id, const QString& name,
                     double length, double x, double y, double heading);

protected:
    /**
     * @brief 绘制事件
     * @param event 绘制事件
     */
    void paintEvent(QPaintEvent* event) override;

    /**
     * @brief 鼠标按下事件
     * @param event 鼠标事件
     */
    void mousePressEvent(QMouseEvent* event) override;

    /**
     * @brief 鼠标移动事件
     * @param event 鼠标事件
     */
    void mouseMoveEvent(QMouseEvent* event) override;

    /**
     * @brief 鼠标释放事件
     * @param event 鼠标事件
     */
    void mouseReleaseEvent(QMouseEvent* event) override;

    /**
     * @brief 滚轮事件
     * @param event 滚轮事件
     */
    void wheelEvent(QWheelEvent* event) override;

private:
    /**
     * @brief 绘制网格
     * @param painter 画家
     */
    void DrawGrid(QPainter& painter);

    /**
     * @brief 绘制道路
     * @param painter 画家
     */
    void DrawRoads(QPainter& painter);

    /**
     * @brief 绘制单个道路
     * @param painter 画家
     * @param road 道路
     */
    void DrawRoad(QPainter& painter, const map_base::Road& road);

    /**
     * @brief 绘制车道
     * @param painter 画家
     * @param road 道路
     */
    void DrawLanes(QPainter& painter, const map_base::Road& road);

    /**
     * @brief 绘制车道边界线
     * @param painter 画家
     * @param road 道路
     * @param s_start 起始s坐标
     * @param s_end 结束s坐标
     * @param offset_start 起始偏移
     * @param offset_end 结束偏移
     * @param pen 画笔
     */
    void DrawLaneBorderLine(QPainter& painter, const map_base::Road& road,
                        double s_start, double s_end, 
                        double offset_start, double offset_end,
                        const QPen& pen);

    /**
     * @brief 绘制选择框
     * @param painter 画家
     */
    void DrawSelection(QPainter& painter);

    /**
     * @brief 坐标转换：世界坐标转屏幕坐标
     * @param world_pos 世界坐标
     * @return 屏幕坐标
     */
    QPoint WorldToScreen(const map_base::Point2d& world_pos) const;

    /**
     * @brief 坐标转换：屏幕坐标转世界坐标
     * @param screen_pos 屏幕坐标
     * @return 世界坐标
     */
    map_base::Point2d ScreenToWorld(const QPointF& screen_pos) const;

    std::shared_ptr<editor::MapEditor> map_editor_;

    // 视图参数
    EditTool current_tool_ = EditTool::SELECT;
    double scale_ = 1.0;           // 缩放比例
    QPointF offset_;                // 偏移
    QPointF last_mouse_pos_;        // 上次鼠标位置
    bool is_panning_ = false;       // 是否正在平移

    // 选择
    editor::Selection current_selection_;

    // 添加道路状态
    bool is_adding_road_ = false;
    map_base::Point2d road_start_pos_;
    map_base::Point2d road_current_pos_;
};

}  // namespace display

