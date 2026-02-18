# OpenDRIVE地图编辑器 - Phase 2: I/O 能力 PRD

## 1. 概述

本文档描述OpenDRIVE地图编辑器I/O能力阶段的设计与实现。I/O能力是编辑器与外部数据交互的核心，包括解析XODR文件、写入XODR文件以及数据验证。

### 1.1 阶段目标

- 实现XODR文件解析（XodrReader）
- 实现XODR文件写入（XodrWriter）
- 实现地图数据验证（XodrValidator）
- 支持OpenDRIVE 1.4/1.6规范

### 1.2 交付物

| 交付物 | 说明 |
|--------|------|
| XodrReader | XODR文件解析器 |
| XodrWriter | XODR文件写入器 |
| XodrValidator | 地图数据验证器 |
| 单元测试 | 验证I/O功能的正确性 |

---

## 2. XodrReader - XODR文件解析器

### 2.1 功能概述

XodrReader负责将OpenDRIVE格式的XODR文件解析为map_base数据模型。

### 2.2 API接口

```cpp
class XodrReader {
public:
    /**
     * @brief 从文件读取XODR
     * @param file_path 文件路径
     * @return 解析后的地图指针
     */
    std::unique_ptr<OpenDriveMap> read(const std::string& file_path);

    /**
     * @brief 从字符串读取XODR
     * @param content XODR内容
     * @return 解析后的地图指针
     */
    std::unique_ptr<OpenDriveMap> read_from_string(const std::string& content);

    /**
     * @brief 获取错误信息
     */
    const std::string& error_message() const;

    /**
     * @brief 是否有错误
     */
    bool has_error() const;
};
```

### 2.3 支持的OpenDRIVE元素

#### 2.3.1 Header

| 属性 | 说明 | 支持 |
|------|------|------|
| revMajor | 主版本号 | ✅ |
| revMinor | 副版本号 | ✅ |
| name | 地图名称 | ✅ |
| geoReference | 地理参考 | ✅ |

#### 2.3.2 Road

| 元素 | 说明 | 支持 |
|------|------|------|
| link | 道路链接 | ✅ |
| planView | 平面几何 | ✅ |
| lanes | 车道信息 | ✅ |

#### 2.3.3 PlanView - 几何元素

| 元素 | 说明 | 支持 |
|------|------|------|
| line | 直线 | ✅ |
| arc | 圆弧 | ✅ |
| spiral | 螺旋线 | ✅ |
| paramPoly3 | 三次多项式 | ✅ |

#### 2.3.4 Lanes

| 元素 | 说明 | 支持 |
|------|------|------|
| laneSection | 车道段 | ✅ |
| lane | 车道 | ✅ |
| width | 车道宽度 | ✅ |
| link | 车道链接 | ✅ |
| roadMark | 道路标线 | ⏳ |
| speed | 速度限制 | ⏳ |

**说明**：
- ✅ 完全支持
- ⏳ 部分支持（解析但不完整保存）

### 2.4 使用示例

```cpp
#include "map_base/io/xodr_reader.h"

using namespace map_base;

XodrReader reader;
auto map = reader.read("map.xodr");

if (reader.has_error()) {
    std::cerr << "Error: " << reader.error_message() << std::endl;
    return;
}

// 使用解析后的地图
for (size_t i = 0; i < map->num_roads(); ++i) {
    const auto* road = map->get_road(i);
    std::cout << "Road: " << road->id() << std::endl;
}
```

---

## 3. XodrWriter - XODR文件写入器

### 3.1 功能概述

XodrWriter负责将map_base数据模型序列化为OpenDRIVE格式的XODR文件。

### 3.2 API接口

```cpp
class XodrWriter {
public:
    /**
     * @brief 将地图写入文件
     * @param map 地图指针
     * @param file_path 文件路径
     * @return 是否成功
     */
    bool write(const OpenDriveMap& map, const std::string& file_path);

    /**
     * @brief 将地图写入字符串
     * @param map 地图指针
     * @return XODR格式的字符串
     */
    std::string write_to_string(const OpenDriveMap& map);

    /**
     * @brief 获取错误信息
     */
    const std::string& error_message() const;

    /**
     * @brief 是否有错误
     */
    bool has_error() const;

    /**
     * @brief 设置缩进字符串
     */
    void set_indent(const std::string& indent);
};
```

### 3.3 输出格式

- XML声明：支持UTF-8编码
- 缩进：4个空格（可配置）
- 版本：输出为1.6格式
- 自动生成日期

### 3.4 使用示例

```cpp
#include "map_base/io/xodr_writer.h"

using namespace map_base;

// 方式1：写入文件
XodrWriter writer;
if (!writer.write(*map, "output.xodr")) {
    std::cerr << "Error: " << writer.error_message() << std::endl;
}

// 方式2：获取字符串
std::string xodr_content = writer.write_to_string(*map);
std::cout << xodr_content << std::endl;
```

### 3.5 输出示例

```xml
<?xml version="1.0" encoding="UTF-8"?>
<OpenDRIVE>
    <header revMajor="1" revMinor="6" name="My Map" version="1.00" date="2026-02-18" north="0.0" south="0.0" east="0.0" west="0.0">
    </header>
    <road name="Highway" length="1000.000000" id="1" junction="-1">
        <planView>
            <geometry s="0.000000" x="0.000000" y="0.000000" hdg="0.000000" length="500.000000">
                <line/>
            </geometry>
        </planView>
        <lanes>
            <laneSection s="0.000000">
                <left>
                    <lane id="-1" type="driving" level="false">
                        <width sOffset="0.000000" a="3.500000" b="0.000000" c="0.000000" d="0.000000"/>
                    </lane>
                </left>
                <right>
                    <lane id="1" type="driving" level="false">
                        <width sOffset="0.000000" a="3.500000" b="0.000000" c="0.000000" d="0.000000"/>
                    </lane>
                </right>
            </laneSection>
        </lanes>
    </road>
</OpenDRIVE>
```

---

## 4. XodrValidator - 数据验证器

### 4.1 功能概述

XodrValidator负责验证OpenDRIVE地图数据的完整性和一致性。

### 4.2 验证错误结构

```cpp
struct ValidationError {
    enum class Severity {
        kWarning,  // 警告
        kError     // 错误
    };

    Severity severity;
    std::string message;
    std::string path;  // 错误位置路径（XPath风格）
};
```

### 4.3 API接口

```cpp
class XodrValidator {
public:
    /**
     * @brief 验证地图
     * @param map 地图指针
     * @return 验证错误列表
     */
    std::vector<ValidationError> validate(const OpenDriveMap& map);

    /**
     * @brief 是否有错误
     */
    bool has_errors() const;

    /**
     * @brief 是否有警告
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
};
```

### 4.4 验证规则

#### 4.4.1 地图级验证

| 规则 | 严重级别 | 说明 |
|------|----------|------|
| 地图必须包含道路 | Warning | 没有道路的地图没有意义 |

#### 4.4.2 道路级验证

| 规则 | 严重级别 | 说明 |
|------|----------|------|
| 道路ID必填 | Error | id属性不能为空 |
| 道路长度必须为正 | Error | length > 0 |
| PlanView必须有几何元素 | Error | 道路必须包含几何定义 |
| 几何元素长度必须为正 | Error | 每个geometry的length > 0 |
| 几何元素应连续 | Warning | 几何元素s坐标应无缝衔接 |

#### 4.4.3 车道级验证

| 规则 | 严重级别 | 说明 |
|------|----------|------|
| 道路必须有车道段 | Error | lanes节点下必须有laneSection |
| 车道宽度系数a >= 0 | Error | 宽度不能为负 |
| 车道类型不应为none | Warning | 除非明确指定 |

### 4.5 错误路径格式

错误路径采用XPath风格，方便定位问题：

```text
/OpenDRIVE
/road[@id="1"]
/road[@id="1"]/planView
/road[@id="1"]/planView/geometry[0]
/road[@id="1"]/lanes
/road[@id="1"]/lanes/laneSection[0]
/road[@id="1"]/lanes/laneSection[0]/lane[@id="1"]
```

### 4.6 使用示例

```cpp
#include "map_base/io/xodr_validator.h"

using namespace map_base;

XodrValidator validator;
auto errors = validator.validate(*map);

if (validator.has_errors()) {
    std::cerr << "Errors found: " << validator.error_count() << std::endl;
    for (const auto& error : errors) {
        if (error.severity == ValidationError::Severity::kError) {
            std::cerr << "  [ERROR] " << error.path << ": " << error.message << std::endl;
        }
    }
}

if (validator.has_warnings()) {
    std::cerr << "Warnings found: " << validator.warning_count() << std::endl;
    for (const auto& error : errors) {
        if (error.severity == ValidationError::Severity::kWarning) {
            std::cerr << "  [WARNING] " << error.path << ": " << error.message << std::endl;
        }
    }
}
```

---

## 5. 目录结构

```text
src/map_io/
├── CMakeLists.txt
├── xodr_reader.h + .cpp      # XODR文件读取器
├── xodr_writer.h + .cpp       # XODR文件写入器
└── xodr_validator.h + .cpp    # 数据验证器
```

**说明：** 头文件与源文件放在一起，使用 pugixml 进行XML解析。

---

## 6. 技术实现

### 6.1 XML解析

使用 `pugixml` 进行XML解析：

- **优点**：轻量级、跨平台、无Qt依赖、API简洁
- **支持**：C++11+

### 6.2 数据流

```text
XODR文件 → XodrReader → OpenDriveMap → XodrWriter → XODR文件
                     ↓
              XodrValidator → 验证报告
```

### 6.3 错误处理

- XodrReader：解析错误返回nullptr，通过error_message()获取错误信息
- XodrWriter：写入失败返回false，通过error_message()获取错误信息
- XodrValidator：验证结果包含错误列表，支持错误和警告两种级别

---

## 7. 后续工作

### Phase 3: 编辑核心 (2周)

- MapEditor + 撤销/重做
- EditOperation实现
- ValidationEngine
- SelectionManager

### Phase 4: UI 功能 (3周)

- 主窗口 + 道路树
- 属性面板
- 地图视图渲染
- 道路/车道编辑器

---

*本文档将根据项目进展持续更新。*

