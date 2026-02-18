#pragma once

#include <string>
#include <memory>
#include <vector>

namespace map_base {

/**
 * @brief 车道宽度
 *
 * 车道宽度可以是常数，也可以是通过三次多项式描述的变宽
 */
class LaneWidth {
public:
    LaneWidth() = default;
    LaneWidth(double offset, double a, double b, double c, double d);

    double offset() const { return offset_; }
    void set_offset(double offset) { offset_ = offset; }

    double a() const { return a_; }  // 零次项
    double b() const { return b_; }  // 一次项
    double c() const { return c_; }  // 二次项
    double d() const { return d_; }  // 三次项

    void set_a(double a) { a_ = a; }
    void set_b(double b) { b_ = b; }
    void set_c(double c) { c_ = c; }
    void set_d(double d) { d_ = d; }

    /**
     * @brief 获取在s位置对应的宽度
     * @param s 距离车道段起点的里程
     * @return 宽度值
     */
    double get_width_at(double s) const;

    std::unique_ptr<LaneWidth> clone() const;

private:
    double offset_ = 0.0;  // 起始偏移
    double a_ = 0.0;      // 常数项
    double b_ = 0.0;      // 一次项
    double c_ = 0.0;      // 二次项
    double d_ = 0.0;      // 三次项
};

using LaneWidthPtr = std::unique_ptr<LaneWidth>;

/**
 * @brief 车道类型
 */
enum class LaneType {
    kNone,       // 无
    kDriving,   // 驾驶车道
    kStop,      // 停车道
    kShoulder,  // 路肩
    kBiking,    // 自行车道
    kSidewalk,  // 人行道
    kBorder,    // 边界
    kRestricted,// restricted
    kEntry,     // 入口车道
    kExit,      // 出口车道
    kOnRamp,    // 入口匝道
    kOffRamp,   // 出口匝道
    kConnect,   // 连接道
};

/**
 * @brief 车道
 *
 * Lane表示一条车道，包含车道类型、宽度等信息
 */
class Lane {
public:
    Lane() = default;
    explicit Lane(int id);

    int id() const { return id_; }
    void set_id(int id) { id_ = id; }

    LaneType type() const { return type_; }
    void set_type(LaneType type) { type_ = type; }

    /**
     * @brief 添加车道宽度
     */
    void add_width(LaneWidthPtr width);

    /**
     * @brief 获取车道宽度数量
     */
    size_t num_widths() const { return widths_.size(); }

    /**
     * @brief 获取指定索引的车道宽度
     */
    const LaneWidth* get_width(size_t index) const;
    LaneWidth* get_width(size_t index);

    /**
     * @brief 获取在s位置对应的宽度
     */
    double get_width_at(double s) const;

    std::unique_ptr<Lane> clone() const;

private:
    int id_ = 0;                    // 车道ID（负数为左侧，正数为右侧，0为行驶方向中心）
    LaneType type_ = LaneType::kDriving;
    std::vector<LaneWidthPtr> widths_;
};

using LanePtr = std::unique_ptr<Lane>;

}  // namespace map_base

