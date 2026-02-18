#pragma once

#include "map_base/geometry/geometry.h"

#include <string>

namespace map_base {

/**
 * @brief 参数多项式范围类型
 */
enum class Poly3Range {
    kArcLength,    ///< p 从 0 到 geometry length
    kNormalized    ///< p 从 0 到 1
};

/**
 * @brief 参数化三次多项式几何元素
 *
 * 在OpenDRIVE中，paramPoly3用于描述复杂的曲线。
 * 参数方程（局部坐标系，p为参数）：
 *   U(p) = aU + bU*p + cU*p^2 + dU*p^3
 *   V(p) = aV + bV*p + cV*p^2 + dV*p^3
 *
 * 其中 p 可以是弧长（arcLength）或归一化值（normalized）
 */
class ParamPoly3 : public Geometry {
public:
    /**
     * @brief 构造函数
     * @param s 起始s坐标
     * @param x 起始x坐标
     * @param y 起始y坐标
     * @param heading 起始航向角
     * @param length 多项式长度
     * @param aU U方向多项式系数 aU
     * @param bU U方向多项式系数 bU
     * @param cU U方向多项式系数 cU
     * @param dU U方向多项式系数 dU
     * @param aV V方向多项式系数 aV
     * @param bV V方向多项式系数 bV
     * @param cV V方向多项式系数 cV
     * @param dV V方向多项式系数 dV
     * @param range 参数范围
     */
    ParamPoly3(double s, double x, double y, double heading, double length,
           double aU, double bU, double cU, double dU,
           double aV = 0.0, double bV = 0.0, double cV = 0.0, double dV = 0.0,
           Poly3Range range = Poly3Range::kArcLength);

    double length() const override { return length_; }
    void set_length(double length) { length_ = length; }

    // U方向系数
    double aU() const { return aU_; }
    double bU() const { return bU_; }
    double cU() const { return cU_; }
    double dU() const { return dU_; }

    // V方向系数
    double aV() const { return aV_; }
    double bV() const { return bV_; }
    double cV() const { return cV_; }
    double dV() const { return dV_; }

    // 参数范围
    Poly3Range range() const { return range_; }
    void set_range(Poly3Range range) { range_ = range; }

    Point2d get_point_at(double s) const override;
    double get_heading_at(double s) const override;
    double get_curvature_at(double s) const override;

    std::unique_ptr<Geometry> clone() const override;

private:
    /**
     * @brief 将s坐标转换为p参数
     */
    double s_to_p(double s) const;

    /**
     * @brief 计算U坐标
     */
    double calc_u(double p) const;

    /**
     * @brief 计算V坐标
     */
    double calc_v(double p) const;

    /**
     * @brief 计算dU/dp
     */
    double calc_du(double p) const;

    /**
     * @brief 计算dV/dp
     */
    double calc_dv(double p) const;

    /**
     * @brief 计算d2U/dp2
     */
    double calc_ddu(double p) const;

    /**
     * @brief 计算d2V/dp2
     */
    double calc_ddv(double p) const;

    double length_ = 0.0;

    // U方向系数
    double aU_ = 0.0;
    double bU_ = 0.0;
    double cU_ = 0.0;
    double dU_ = 0.0;

    // V方向系数
    double aV_ = 0.0;
    double bV_ = 0.0;
    double cV_ = 0.0;
    double dV_ = 0.0;

    Poly3Range range_ = Poly3Range::kArcLength;
};

}  // namespace map_base
