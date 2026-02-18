#pragma once

#include <QDialog>

// 前向声明
namespace Ui {
class SettingsDialog;
}

namespace display {

/**
 * @brief 设置对话框
 *
 * 用于配置编辑器外观和显示设置
 */
class SettingsDialog : public QDialog {
    Q_OBJECT

public:
    explicit SettingsDialog(QWidget* parent = nullptr);
    ~SettingsDialog();

signals:
    /**
     * @brief 设置更改信号
     */
    void SettingsChanged();

private slots:
    void OnShowGridToggled(bool checked);
    void OnGridSpacingChanged(double spacing);
    void OnGridColorClicked();
    void OnShowCenterLineToggled(bool checked);
    void OnCenterLineColorClicked();
    void OnShowLaneCenterLineToggled(bool checked);
    void OnLaneCenterLineColorClicked();
    void OnShowLaneBoundaryToggled(bool checked);
    void OnLaneBoundaryColorClicked();
    void OnBackgroundColorClicked();

    void OnRoadFillColorClicked();
    void OnLaneColorForwardClicked();
    void OnLaneColorReverseClicked();
    void OnSelectionColorClicked();
    void OnJunctionColorClicked();

    void OnAccepted();
    void OnApplyClicked();

private:
    void InitUI();
    void ConnectSignals();
    void UpdateColorButtons();
    void closeEvent(QCloseEvent* event) override;

    Ui::SettingsDialog* ui = nullptr;
};

}  // namespace display
