#pragma once

#include <QDialog>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QComboBox>
#include <QSpinBox>
#include <QDoubleSpinBox>

namespace map_base {
class Lane;
}  // namespace map_base

namespace display {

/**
 * @brief 车道编辑器对话框
 *
 * 用于创建和编辑车道属性的对话框。
 */
class LaneEditorDialog : public QDialog {
    Q_OBJECT

public:
    /**
     * @brief 编辑模式
     */
    enum class Mode {
        CREATE,  ///< 创建新车道
        EDIT     ///< 编辑现有车道
    };

    explicit LaneEditorDialog(QWidget* parent = nullptr);
    ~LaneEditorDialog();

    /**
     * @brief 设置编辑模式
     * @param mode 模式
     */
    void SetMode(Mode mode);

    /**
     * @brief 设置车道数据（编辑模式）
     * @param lane 车道
     */
    void SetLane(const map_base::Lane& lane);

    /**
     * @brief 获取车道ID
     * @return 车道ID
     */
    int GetLaneId() const;

    /**
     * @brief 获取车道类型
     * @return 车道类型
     */
    QString GetLaneType() const;

    /**
     * @brief 获取车道宽度a系数
     * @return a系数
     */
    double GetWidthA() const;

    /**
     * @brief 获取车道宽度b系数
     * @return b系数
     */
    double GetWidthB() const;

    /**
     * @brief 获取车道宽度c系数
     * @return c系数
     */
    double GetWidthC() const;

    /**
     * @brief 获取车道宽度d系数
     * @return d系数
     */
    double GetWidthD() const;

signals:
    /**
     * @brief 车道创建信号
     * @param lane_id 车道ID
     * @param type 车道类型
     * @param a a系数
     * @param b b系数
     * @param c c系数
     * @param d d系数
     */
    void LaneCreated(int lane_id, const QString& type,
                    double a, double b, double c, double d);

    /**
     * @brief 车道更新信号
     * @param lane_id 车道ID
     * @param type 车道类型
     * @param a a系数
     * @param b b系数
     * @param c c系数
     * @param d d系数
     */
    void LaneUpdated(int lane_id, const QString& type,
                    double a, double b, double c, double d);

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
    int original_lane_id_;

    // UI组件
    QSpinBox* lane_id_spin_ = nullptr;
    QComboBox* lane_type_combo_ = nullptr;
    QDoubleSpinBox* width_a_spin_ = nullptr;
    QDoubleSpinBox* width_b_spin_ = nullptr;
    QDoubleSpinBox* width_c_spin_ = nullptr;
    QDoubleSpinBox* width_d_spin_ = nullptr;
    QDialogButtonBox* button_box_ = nullptr;
};

}  // namespace display

