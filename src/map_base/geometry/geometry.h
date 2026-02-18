#pragma once

#include "map_base/geometry/point2d.h"
#include "map_base/geometry/pose2d.h"

#include <memory>

namespace map_base {

/**
 * @brief 几何元素类型
 */
enum class GeometryType {
    kLine,     // 直线
    kArc,      // 圆弧
    kSpiral,   // 螺旋线
    kPoly3     // 三次多项式
};

/**
 * @brief 几何元素基类
 *
 * OpenDRIVE中的几何元素定义道路中心线的形状。
 * 所有几何元素在局部坐标系下描述（参考坐标系）。
 */
class Geometry {
public:
    virtual ~Geometry() = default;

    /**
     * @brief 获取几何元素类型
     */
    GeometryType type() const { return type_; }

    /**
     * @brief 获取起始位置s坐标
     */
    double s() const { return s_; }

    /**
     * @brief 设置起始位置s坐标
     */
    void set_s(double s) { s_ = s; }

    /**
     * @brief 获取x坐标（局部坐标系）
     */
    double x() const { return x_; }

    /**
     * @brief 获取y坐标（局部坐标系）
     */
    double y() const { return y_; }

    /**
     * @brief 获取起始航向角（弧度）
     */
    double heading() const { return heading_; }

    /**
     * @brief 获取几何元素长度
     */
    virtual double length() const = 0;

    /**
     * @brief 获取在s位置对应的局部坐标点
     * @param s 距离起始点的里程
     * @return 局部坐标系下的点
     */
    virtual Point2d get_point_at(double s) const = 0;

    /**
     * @brief 获取在s位置对应的航向角
     * @param s 距离起始点的里程
     * @return 弧度制的航向角
     */
    virtual double get_heading_at(double s) const = 0;

    /**
     * @brief 获取在s位置对应的曲率
     * @param s 距离起始点的里程
     * @return 曲率值
     */
    virtual double get_curvature_at(double s) const = 0;

    /**
     * @brief 创建一个深拷贝
     */
    virtual std::unique_ptr<Geometry> clone() const = 0;

protected:
    Geometry(GeometryType type, double s, double x, double y, double heading)
        : type_(type), s_(s), x_(x), y_(y), heading_(heading) {}

    GeometryType type_;
    double s_ = 0.0;        // 起始s坐标
    double x_ = 0.0;        // 起始x坐标（局部）
    double y_ = 0.0;        // 起始y坐标（局部）
    double heading_ = 0.0;  // 起始航向角
};

// 使用unique_ptr的别名
using GeometryPtr = std::unique_ptr<Geometry>;

}  // namespace map_base

