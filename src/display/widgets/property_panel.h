#pragma once

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QComboBox>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include "editor/map_editor.h"

namespace display {

/**
 * @brief 属性面板
 *
 * 显示选中元素的属性，并允许用户编辑
 */
class PropertyPanel : public QWidget {
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父窗口
     */
    explicit PropertyPanel(QWidget* parent = nullptr);

    /**
     * @brief 设置地图编辑器
     * @param editor 地图编辑器指针
     */
    void SetMapEditor(std::shared_ptr<editor::MapEditor> editor);

    /**
     * @brief 更新显示内容
     */
    void Refresh();

signals:
    /**
     * @brief 属性已更改信号
     */
    void PropertyChanged();

public slots:
    /**
     * @brief 显示选中元素的属性
     * @param selection 选择信息
     */
    void ShowSelectionProperties(const editor::Selection& selection);

private slots:
    /**
     * @brief 应用属性更改
     */
    void OnApplyChanges();

private:
    /**
     * @brief 显示道路属性
     * @param road_id 道路ID
     */
    void ShowRoadProperties(const std::string& road_id);

    /**
     * @brief 显示车道属性
     * @param road_id 道路ID
     * @param section_index 车道段索引
     * @param lane_id 车道ID
     */
    void ShowLaneProperties(const std::string& road_id, int section_index, int lane_id);

    /**
     * @brief 显示车道段属性
     * @param road_id 道路ID
     * @param section_index 车道段索引
     */
    void ShowLaneSectionProperties(const std::string& road_id, int section_index);

    /**
     * @brief 清空属性面板
     */
    void ClearProperties();

    std::shared_ptr<editor::MapEditor> map_editor_;
    editor::Selection current_selection_;

    // 布局
    QVBoxLayout* main_layout_ = nullptr;
    QGroupBox* info_group_ = nullptr;
    QGroupBox* geometry_group_ = nullptr;
    QGroupBox* lane_group_ = nullptr;

    // 属性控件 - 基本信息
    QLabel* type_label_ = nullptr;
    QLabel* id_label_ = nullptr;
    QLineEdit* name_edit_ = nullptr;
    QDoubleSpinBox* length_spin_ = nullptr;
    QSpinBox* link_road_spin_ = nullptr;
    QSpinBox* lane_section_count_spin_ = nullptr;
    QSpinBox* geometry_count_spin_ = nullptr;

    // 属性控件 - 几何信息
    QDoubleSpinBox* s_offset_spin_ = nullptr;
    QDoubleSpinBox* heading_spin_ = nullptr;

    // 属性控件 - 车道信息
    QSpinBox* lane_id_spin_ = nullptr;
    QComboBox* lane_type_combo_ = nullptr;
    QLabel* lane_width_count_label_ = nullptr;
};

}  // namespace display
