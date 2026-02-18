#include "map_base/geometry/param_poly3.h"

#include <cmath>

namespace map_base {

ParamPoly3::ParamPoly3(double s, double x, double y, double heading, double length,
             double aU, double bU, double cU, double dU,
             double aV, double bV, double cV, double dV,
             Poly3Range range)
    : Geometry(GeometryType::kPoly3, s, x, y, heading),
      length_(length),
      aU_(aU), bU_(bU), cU_(cU), dU_(dU),
      aV_(aV), bV_(bV), cV_(cV), dV_(dV),
      range_(range) {}

double ParamPoly3::s_to_p(double s) const {
    if (range_ == Poly3Range::kNormalized) {
        // normalized: p 从 0 到 1
        if (length_ > 0.0) {
            return s / length_;
        }
        return 0.0;
    } else {
        // arcLength: p 从 0 到 length
        return s;
    }
}

double ParamPoly3::calc_u(double p) const {
    return aU_ + bU_ * p + cU_ * p * p + dU_ * p * p * p;
}

double ParamPoly3::calc_v(double p) const {
    return aV_ + bV_ * p + cV_ * p * p + dV_ * p * p * p;
}

double ParamPoly3::calc_du(double p) const {
    return bU_ + 2.0 * cU_ * p + 3.0 * dU_ * p * p;
}

double ParamPoly3::calc_dv(double p) const {
    return bV_ + 2.0 * cV_ * p + 3.0 * dV_ * p * p;
}

double ParamPoly3::calc_ddu(double p) const {
    return 2.0 * cU_ + 6.0 * dU_ * p;
}

double ParamPoly3::calc_ddv(double p) const {
    return 2.0 * cV_ + 6.0 * dV_ * p;
}

Point2d ParamPoly3::get_point_at(double s) const {
    if (s < 0) {
        return Point2d(x_, y_);
    }

    double p = s_to_p(s);
    double cos_h = std::cos(heading_);
    double sin_h = std::sin(heading_);

    // 使用多项式计算局部坐标
    double local_u = calc_u(p);
    double local_v = calc_v(p);

    // 转换到全局坐标系
    // x = x0 + u*cos(heading) - v*sin(heading)
    // y = y0 + u*sin(heading) + v*cos(heading)
    double global_x = x_ + local_u * cos_h - local_v * sin_h;
    double global_y = y_ + local_u * sin_h + local_v * cos_h;

    return Point2d(global_x, global_y);
}

double ParamPoly3::get_heading_at(double s) const {
    if (s < 0) {
        return heading_;
    }

    double p = s_to_p(s);
    double du = calc_du(p);
    double dv = calc_dv(p);

    // 局部坐标系下的切线方向
    double local_heading = std::atan2(dv, du);

    // 转换到全局坐标系
    return heading_ + local_heading;
}

double ParamPoly3::get_curvature_at(double s) const {
    if (s < 0) {
        return 0.0;
    }

    double p = s_to_p(s);
    double du = calc_du(p);
    double dv = calc_dv(p);
    double ddu = calc_ddu(p);
    double ddv = calc_ddv(p);

    // 参数形式的曲率公式: k = (u'v'' - v'u'') / (u'^2 + v'^2)^(3/2)
    double denom = du * du + dv * dv;
    if (std::abs(denom) < 1e-10) {
        return 0.0;
    }

    double curvature = (du * ddv - dv * ddu) / std::pow(denom, 1.5);
    return curvature;
}

std::unique_ptr<Geometry> ParamPoly3::clone() const {
    return std::make_unique<ParamPoly3>(s_, x_, y_, heading_, length_,
                                   aU_, bU_, cU_, dU_,
                                   aV_, bV_, cV_, dV_,
                                   range_);
}

}  // namespace map_base
