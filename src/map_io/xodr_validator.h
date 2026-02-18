#pragma once

#include "map_base/open_drive_map.h"

#include <string>
#include <vector>

namespace map_base {

/**
 * @brief 验证结果
 */
struct ValidationError {
    enum class Severity {
        kWarning,  // 警告
        kError     // 错误
    };

    Severity severity;
    std::string message;
    std::string path;  // 错误位置路径
};

/**
 * @brief XODR文件验证器
 *
 * 负责验证OpenDRIVE地图数据的完整性和一致性
 */
class XodrValidator {
public:
    XodrValidator() = default;

    /**
     * @brief 验证地图
     * @param map 地图指针
     * @return 验证错误列表（空表示验证通过）
     */
    std::vector<ValidationError> validate(const OpenDriveMap& map);

    /**
     * @brief 获取是否有错误
     */
    bool has_errors() const;

    /**
     * @brief 获取是否有警告
     */
    bool has_warnings() const;

    /**
     * @brief 获取错误数量
     */
    size_t error_count() const;

    /**
     * @brief 获取警告数量
     */
    size_t warning_count() const;

    /**
     * @brief 清除验证结果
     */
    void clear();

private:
    /**
     * @brief 验证道路
     */
    void validate_road(const Road& road, const std::string& road_id);

    /**
     * @brief 验证PlanView
     */
    void validate_plan_view(const Road& road);

    /**
     * @brief 验证车道段
     */
    void validate_lane_sections(const Road& road);

    /**
     * @brief 验证车道
     */
    void validate_lane(const Lane& lane, const std::string& section_path);

    /**
     * @brief 添加错误
     */
    void add_error(const std::string& message, const std::string& path);

    /**
     * @brief 添加警告
     */
    void add_warning(const std::string& message, const std::string& path);

    std::vector<ValidationError> errors_;
};

}  // namespace map_base
