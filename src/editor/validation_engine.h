#pragma once

#include <string>
#include <vector>

#include "map_base/open_drive_map.h"

namespace map_base {
class OpenDriveMap;
class Road;
class Junction;
class PlanView;
}  // namespace map_base

namespace editor {

/**
 * @brief 验证错误/警告/信息
 */
struct EditorValidationError {
    enum class Severity {
        INFO,
        WARNING,
        ERROR
    };

    Severity severity;
    std::string message;
    std::string location;  // 例如: "Road:1/LaneSection:0/Lane:1"
    std::string code;      // 例如: "E001", "W002"

    std::string to_string() const;
};

/**
 * @brief 验证结果
 */
struct EditorValidationResult {
    std::vector<EditorValidationError> errors;
    std::vector<EditorValidationError> warnings;
    std::vector<EditorValidationError> infos;

    bool IsOk() const { return errors.empty(); }
    int GetErrorCount() const { return static_cast<int>(errors.size()); }
    int GetWarningCount() const { return static_cast<int>(warnings.size()); }
    int GetInfoCount() const { return static_cast<int>(infos.size()); }
    int GetTotalCount() const { return GetErrorCount() + GetWarningCount() + GetInfoCount(); }

    void AddError(const std::string& message, const std::string& location, const std::string& code = "");
    void AddWarning(const std::string& message, const std::string& location, const std::string& code = "");
    void AddInfo(const std::string& message, const std::string& location, const std::string& code = "");
};

/**
 * @brief 验证引擎
 *
 * 提供完整的地图验证功能，包括道路几何、车道连接、交叉口等。
 */
class ValidationEngine {
public:
    ValidationEngine() = default;

    /**
     * @brief 完整验证
     * @param map 地图
     * @return 验证结果
     */
    EditorValidationResult Validate(const map_base::OpenDriveMap& map);

    /**
     * @brief 验证单条道路
     * @param road 道路
     * @return 验证结果
     */
    EditorValidationResult ValidateRoad(const map_base::Road& road);

    /**
     * @brief 验证车道连接性
     * @param road 道路
     * @return 验证结果
     */
    EditorValidationResult ValidateLaneConnectivity(const map_base::Road& road);

    /**
     * @brief 验证交叉口
     * @param junction 交叉口
     * @return 验证结果
     */
    EditorValidationResult ValidateJunction(const map_base::Junction& junction);

    /**
     * @brief 验证几何元素
     * @param plan_view 平面几何
     * @return 验证结果
     */
    EditorValidationResult ValidateGeometry(const map_base::PlanView& plan_view);

    /**
     * @brief 验证道路链接
     * @param map 地图
     * @return 验证结果
     */
    EditorValidationResult ValidateRoadLinks(const map_base::OpenDriveMap& map);

    /**
     * @brief 验证道路连续性
     * @param map 地图
     * @return 验证结果
     */
    EditorValidationResult ValidateRoadContinuity(const map_base::OpenDriveMap& map);

    // ============ 配置 ============

    /**
     * @brief 设置验证严格模式
     * @param strict 是否严格
     */
    void SetStrictMode(bool strict) { strict_mode_ = strict; }

    /**
     * @brief 获取验证严格模式
     * @return 是否严格
     */
    bool IsStrictMode() const { return strict_mode_; }

private:
    bool strict_mode_ = false;

    void AddError(EditorValidationResult& result, const std::string& message,
                  const std::string& location, const std::string& code = "");
    void AddWarning(EditorValidationResult& result, const std::string& message,
                   const std::string& location, const std::string& code = "");
    void AddInfo(EditorValidationResult& result, const std::string& message,
                const std::string& location, const std::string& code = "");
};

}  // namespace editor

