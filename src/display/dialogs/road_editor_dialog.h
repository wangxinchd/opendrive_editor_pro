#pragma once

#include <QDialog>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QMessageBox>

#include "map_base/lane/road.h"

namespace display {

/**
 * @brief 道路编辑器对话框
 *
 * 用于创建和编辑道路属性的对话框。
 */
class RoadEditorDialog : public QDialog {
    Q_OBJECT

public:
    /**
     * @brief 编辑模式
     */
    enum class Mode {
        CREATE,  ///< 创建新道路
        EDIT     ///< 编辑现有道路
    };

    explicit RoadEditorDialog(QWidget* parent = nullptr);
    ~RoadEditorDialog();

    /**
     * @brief 设置编辑模式
     * @param mode 模式
     */
    void SetMode(Mode mode);

    /**
     * @brief 设置道路数据（编辑模式）
     * @param road 道路
     */
    void SetRoad(const map_base::Road& road);

    /**
     * @brief 获取道路ID
     * @return 道路ID
     */
    QString GetRoadId() const;

    /**
     * @brief 获取道路名称
     * @return 道路名称
     */
    QString GetRoadName() const;

    /**
     * @brief 获取道路长度
     * @return 道路长度
     */
    double GetRoadLength() const;

    /**
     * @brief 获取起点X坐标
     * @return X坐标
     */
    double GetStartX() const;

    /**
     * @brief 获取起点Y坐标
     * @return Y坐标
     */
    double GetStartY() const;

    /**
     * @brief 获取起点航向
     * @return 航向（弧度）
     */
    double GetStartHeading() const;

signals:
    /**
     * @brief 道路创建信号
     * @param road_id 道路ID
     * @param name 名称
     * @param length 长度
     * @param x X坐标
     * @param y Y坐标
     * @param heading 航向
     */
    void RoadCreated(const QString& road_id, const QString& name,
                     double length, double x, double y, double heading);

    /**
     * @brief 道路更新信号
     * @param road_id 道路ID
     * @param name 名称
     */
    void RoadUpdated(const QString& road_id, const QString& name);

private slots:
    /**
     * @brief 接受按钮点击
     */
    void onAccepted();

    /**
     * @brief 验证输入
     * @return 是否有效
     */
    bool validateInput();

private:
    /**
     * @brief 创建UI
     */
    void createUI();

    Mode mode_;
    QString original_road_id_;

    // UI组件
    QLineEdit* road_id_edit_ = nullptr;
    QLineEdit* road_name_edit_ = nullptr;
    QDoubleSpinBox* length_spin_ = nullptr;
    QDoubleSpinBox* start_x_spin_ = nullptr;
    QDoubleSpinBox* start_y_spin_ = nullptr;
    QDoubleSpinBox* start_hdg_spin_ = nullptr;
    QDialogButtonBox* button_box_ = nullptr;
};

}  // namespace display

