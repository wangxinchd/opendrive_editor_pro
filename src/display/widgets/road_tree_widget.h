#pragma once

#include <QTreeWidget>
#include <QTreeWidgetItem>

#include "editor/map_editor.h"

namespace display {

/**
 * @brief 道路树控件
 *
 * 显示地图中的道路结构，支持选择和上下文菜单
 */
class RoadTreeWidget : public QTreeWidget {
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父窗口
     */
    explicit RoadTreeWidget(QWidget* parent = nullptr);

    /**
     * @brief 设置地图编辑器
     * @param editor 地图编辑器指针
     */
    void SetMapEditor(std::shared_ptr<editor::MapEditor> editor);

    /**
     * @brief 更新树内容
     */
    void Refresh();

signals:
    /**
     * @brief 选择项目信号
     * @param selection 选择信息
     */
    void ItemSelected(const editor::Selection& selection);

    /**
     * @brief 项目双击信号
     * @param selection 选择信息
     */
    void ItemDoubleClicked(const editor::Selection& selection);

protected:
    /**
     * @brief 处理双击事件
     * @param item 项目
     * @param column 列
     */
    void mouseDoubleClickEvent(QMouseEvent* event) override;

private slots:
    /**
     * @brief 处理选择变化
     */
    void OnSelectionChanged();

private:
    /**
     * @brief 构建树项目
     */
    void BuildTree();

    /**
     * @brief 从道路构建树项目
     * @param road 道路
     * @param parent_item 父项目
     */
    void BuildRoadTree(const map_base::Road* road, QTreeWidgetItem* parent_item);

    std::shared_ptr<editor::MapEditor> map_editor_;
};

}  // namespace display

