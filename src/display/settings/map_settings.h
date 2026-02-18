#pragma once

#include <QColor>
#include <QObject>
#include <QSettings>
#include <Qt>

namespace display {

/**
 * @brief 地图显示设置类
 *
 * 存储编辑器外观和行为的配置
 */
class MapSettings : public QObject {
    Q_OBJECT

public:
    /**
     * @brief 获取单例实例
     * @return 设置实例
     */
    static MapSettings& Instance();

    /**
     * @brief 加载设置
     */
    void Load();

    /**
     * @brief 保存设置
     */
    void Save();

    // 显示设置
    bool show_grid() const { return show_grid_; }
    double grid_spacing() const { return grid_spacing_; }
    QColor grid_color() const { return grid_color_; }
    bool show_reference_line() const { return show_reference_line_; }
    QColor reference_line_color() const { return reference_line_color_; }
    bool show_lane_center_line() const { return show_lane_center_line_; }
    QColor lane_center_line_color() const { return lane_center_line_color_; }
    Qt::PenStyle lane_center_line_style() const { return lane_center_line_style_; }
    bool show_lane_boundary() const { return show_lane_boundary_; }
    QColor lane_boundary_color() const { return lane_boundary_color_; }
    QColor background_color() const { return background_color_; }

    // 道路元素颜色
    QColor road_fill_color() const { return road_fill_color_; }
    QColor lane_color_forward() const { return lane_color_forward_; }
    QColor lane_color_reverse() const { return lane_color_reverse_; }
    QColor selection_color() const { return selection_color_; }
    QColor junction_color() const { return junction_color_; }

signals:
    /**
     * @brief 设置更改信号
     */
    void SettingsChanged();

public slots:
    // 显示设置
    void set_show_grid(bool show) { show_grid_ = show; emit SettingsChanged(); }
    void set_grid_spacing(double spacing) { grid_spacing_ = spacing; emit SettingsChanged(); }
    void set_grid_color(const QColor& color) { grid_color_ = color; emit SettingsChanged(); }
    void set_show_reference_line(bool show) { show_reference_line_ = show; emit SettingsChanged(); }
    void set_reference_line_color(const QColor& color) { reference_line_color_ = color; emit SettingsChanged(); }
    void set_show_lane_center_line(bool show) { show_lane_center_line_ = show; emit SettingsChanged(); }
    void set_lane_center_line_color(const QColor& color) { lane_center_line_color_ = color; emit SettingsChanged(); }
    void set_lane_center_line_style(Qt::PenStyle style) { lane_center_line_style_ = style; emit SettingsChanged(); }
    void set_show_lane_boundary(bool show) { show_lane_boundary_ = show; emit SettingsChanged(); }
    void set_lane_boundary_color(const QColor& color) { lane_boundary_color_ = color; emit SettingsChanged(); }
    void set_background_color(const QColor& color) { background_color_ = color; emit SettingsChanged(); }

    // 道路元素颜色
    void set_road_fill_color(const QColor& color) { road_fill_color_ = color; emit SettingsChanged(); }
    void set_lane_color_forward(const QColor& color) { lane_color_forward_ = color; emit SettingsChanged(); }
    void set_lane_color_reverse(const QColor& color) { lane_color_reverse_ = color; emit SettingsChanged(); }
    void set_selection_color(const QColor& color) { selection_color_ = color; emit SettingsChanged(); }
    void set_junction_color(const QColor& color) { junction_color_ = color; emit SettingsChanged(); }

private:
    MapSettings();
    ~MapSettings() = default;
    MapSettings(const MapSettings&) = delete;
    MapSettings& operator=(const MapSettings&) = delete;

    // 显示设置
    bool show_grid_ = true;
    double grid_spacing_ = 10.0;
    QColor grid_color_ = QColor("#CCCCCC");
    bool show_reference_line_ = true;
    QColor reference_line_color_ = QColor("#FF0000");
    bool show_lane_center_line_ = true;
    QColor lane_center_line_color_ = QColor("#808080");
    Qt::PenStyle lane_center_line_style_ = Qt::DotLine;
    bool show_lane_boundary_ = true;
    QColor lane_boundary_color_ = QColor("#0000FF");
    QColor background_color_ = QColor("#FFFFFF");

    // 道路元素颜色
    QColor road_fill_color_ = QColor("#E0E0E0");
    QColor lane_color_forward_ = QColor("#808080");
    QColor lane_color_reverse_ = QColor("#A0A0A0");
    QColor selection_color_ = QColor("#FFFF00");
    QColor junction_color_ = QColor("#90EE90");

    QSettings settings_;
};

}  // namespace display

