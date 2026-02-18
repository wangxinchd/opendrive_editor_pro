# OpenDRIVE地图编辑器 - Phase 1: 基础设施 PRD

## 1. 概述

本文档描述OpenDRIVE地图编辑器基础设施阶段的设计与实现。基础设施阶段是整个编辑器的核心，目标是构建独立的数据模型，为后续的I/O能力、编辑功能和UI开发奠定基础。

### 1.1 阶段目标

- 构建独立的 `map_base` 数据模型
- 支持OpenDRIVE 1.6规范中的核心几何类型
- 实现从数据模型到地图元素的完整映射
- 为后续Phase 2-4提供稳定的API

### 1.2 交付物

| 交付物 | 说明 |
|--------|------|
| CMake项目结构 | 规范化的C++项目结构 |
| 基础数据类型 | Point2d, Pose2d等 |
| 几何元素系统 | Line, Arc, Spiral, ParamPoly3 |
| 道路数据结构 | PlanView, Lane, LaneSection, Road |
| 地图根节点 | OpenDriveMap |

---

## 2. 架构设计

### 2.1 整体架构

```text
┌─────────────────────────────────────────────────────────┐
│                      OpenDriveMap                       │
│  (地图根节点，包含所有道路Road)                          │
└─────────────────────────────────────────────────────────┘
                           │
           ┌───────────────┴───────────────┐
           ▼                               ▼
    ┌─────────────┐                ┌─────────────┐
    │    Road     │                │   Junction   │
    │  (道路)     │                │   (路口)     │
    └─────────────┘                └─────────────┘
           │
     ┌─────┴─────┐
     ▼           ▼
┌─────────┐ ┌─────────────┐
│PlanView │ │LaneSection  │
│(平面几何)│ │(车道段)     │
└─────────┘ └─────────────┘
     │           │
     │     ┌─────┴─────┐
     │     ▼           ▼
     │  ┌─────┐   ┌─────┐
     │  │Lane │   │Lane │
     │  │(车道)│   │     │
     │  └─────┘   └─────┘
     │
┌────┴────┐
│Geometry │
│(几何元素)│
└─────────┘
```

### 2.2 命名空间

所有代码均在 `map_base` 命名空间下：

```cpp
namespace map_base {
    // 几何相关
    class Point2d;
    class Pose2d;
    class Geometry;
    class Line;
    class Arc;
    class Spiral;
    class ParamPoly3;
    class PlanView;

    // 车道相关
    class Lane;
    class LaneSection;
    class Road;

    // 地图根节点
    class OpenDriveMap;
}
```

---

## 3. 核心模块

### 3.1 基础类型 (Point2d, Pose2d)

#### Point2d - 2D点

```cpp
class Point2d {
public:
    Point2d() = default;
    Point2d(double x, double y);

    double x() const;
    double y() const;
    void set_x(double x);
    void set_y(double y);

    // 运算符重载
    Point2d operator+(const Point2d& other) const;
    Point2d operator-(const Point2d& other) const;
    Point2d operator*(double scalar) const;

    double distance_to(const Point2d& other) const;
    double squared_distance_to(const Point2d& other) const;
};
```

#### Pose2d - 2D位姿

```cpp
class Pose2d {
public:
    Pose2d() = default;
    Pose2d(double x, double y, double heading);

    const Point2d& position() const;
    double x() const;
    double y() const;
    double heading() const;  // 弧度

    // 坐标转换
    Point2d local_to_global(const Point2d& local_point) const;
    Point2d global_to_local(const Point2d& global_point) const;

    Eigen::Matrix3d to_transform_matrix() const;
};
```

### 3.2 几何元素系统

#### Geometry基类

所有几何元素的抽象基类：

```cpp
class Geometry {
public:
    virtual ~Geometry() = default;

    GeometryType type() const;
    double s() const;           // 起始s坐标
    double x() const;           // 起始x坐标（局部）
    double y() const;           // 起始y坐标（局部）
    double heading() const;     // 起始航向角

    virtual double length() const = 0;

    // 在s位置获取点（局部坐标系 → 全局坐标系）
    virtual Point2d get_point_at(double s) const = 0;

    // 在s位置获取航向角
    virtual double get_heading_at(double s) const = 0;

    // 在s位置获取曲率
    virtual double get_curvature_at(double s) const = 0;

    virtual std::unique_ptr<Geometry> clone() const = 0;
};
```

#### 几何元素类型

| 类型 | 类名 | OpenDRIVE元素 | 说明 |
|------|------|---------------|------|
| 直线 | `Line` | `<geometry>`+`<line>` | 最基本的几何元素 |
| 圆弧 | `Arc` | `<geometry>`+`<arc>` | 恒定曲率的曲线 |
| 螺旋线 | `Spiral` | `<geometry>`+`<spiral>` | 曲率线性变化 |
| 多项式 | `ParamPoly3` | `<geometry>`+`<paramPoly3>` | 参数化三次多项式曲线 |

#### Line - 直线

```cpp
class Line : public Geometry {
public:
    Line(double s, double x, double y, double heading, double length);

    double length() const override;
    void set_length(double length);

    Point2d get_point_at(double s) const override;
    double get_heading_at(double s) const override;
    double get_curvature_at(double s) const override;
};
```

参数方程：
- x(s) = x₀ + s × cos(heading)
- y(s) = y₀ + s × sin(heading)

#### Arc - 圆弧

```cpp
class Arc : public Geometry {
public:
    Arc(double s, double x, double y, double heading,
        double length, double curvature);

    double curvature() const;
    void set_curvature(double curvature);

    Point2d get_point_at(double s) const override;
    double get_heading_at(double s) const override;
    double get_curvature_at(double s) const override;
};
```

- 曲率为正：逆时针转弯
- 曲率为负：顺时针转弯
- 曲率 = 1/半径

#### Spiral - 螺旋线

```cpp
class Spiral : public Geometry {
public:
    Spiral(double s, double x, double y, double heading,
           double length, double curv_start, double curv_end);

    double curv_start() const;
    double curv_end() const;
    void set_curv_start(double curv_start);
    void set_curv_end(double curv_end);
};
```

- 曲率从 curv_start 线性变化到 curv_end
- 常用于连接直线和圆弧

#### ParamPoly3 - 参数化三次多项式

```cpp
class ParamPoly3 : public Geometry {
public:
    ParamPoly3(double s, double x, double y, double heading,
          double length, double aU, double bU, double cU, double dU,
          double aV = 0.0, double bV = 0.0, double cV = 0.0, double dV = 0.0,
          Poly3Range range = Poly3Range::kArcLength);

    // U方向系数
    double aU() const;
    double bU() const;
    double cU() const;
    double dU() const;

    // V方向系数
    double aV() const;
    double bV() const;
    double cV() const;
    double dV() const;

    // 参数范围
    Poly3Range range() const;
};
```

> 注意：`poly3` 用于 elevation 和 laneOffset，而 `paramPoly3` 用于 PlanView 几何。

### 3.3 PlanView - 道路平面几何

PlanView存储道路的中心线几何信息：

```cpp
class PlanView {
public:
    PlanView() = default;

    // 添加几何元素（自动计算s坐标）
    void add_geometry(GeometryPtr geometry);

    size_t num_geometries() const;
    const Geometry* get_geometry(size_t index) const;
    Geometry* get_geometry(size_t index);

    double length() const;

    // 获取道路中心线上的点、航向角、曲率
    Point2d get_point_at(double s) const;
    double get_heading_at(double s) const;
    double get_curvature_at(double s) const;

    void clear();
    bool empty() const;
};
```

**工作原理：**
1. 按顺序添加几何元素
2. 第一个几何元素s=0
3. 后续几何元素的s = 前一个几何元素的(s + length)
4. 通过 `get_point_at(s)` 查询任意s位置的点

### 3.4 车道系统

#### LaneWidth - 车道宽度

车道宽度可以是常数，也可以是通过三次多项式描述的变宽：

```cpp
class LaneWidth {
public:
    LaneWidth(double offset, double a, double b, double c, double d);

    // width(s) = a + b*ds + c*ds² + d*ds³
    double get_width_at(double s) const;
};
```

#### Lane - 车道

```cpp
class Lane {
public:
    explicit Lane(int id);  // 车道ID：负数=左侧，正数=右侧，0=中心

    int id() const;
    void set_id(int id);

    LaneType type() const;  // 车道类型
    void set_type(LaneType type);

    void add_width(LaneWidthPtr width);
    double get_width_at(double s) const;
};
```

#### LaneType 枚举

| 值 | 说明 |
|----|------|
| kDriving | 驾驶车道 |
| kStop | 停车道 |
| kShoulder | 路肩 |
| kBiking | 自行车道 |
| kSidewalk | 人行道 |
| kBorder | 边界 |
| kOnRamp | 入口匝道 |
| kOffRamp | 出口匝道 |
| kConnect | 连接道 |

#### LaneSection - 车道段

同一车道段内，车道数量保持不变：

```cpp
class LaneSection {
public:
    explicit LaneSection(double s);  // 起始s坐标

    double s() const;

    void add_lane(LanePtr lane);
    size_t num_lanes() const;
    const Lane* get_lane(int id) const;
    Lane* get_lane(int id);
};
```

### 3.5 Road - 道路

道路是OpenDRIVE的核心元素：

```cpp
class Road {
public:
    explicit Road(const std::string& id);

    const std::string& id() const;
    void set_id(const std::string& id);

    const std::string& name() const;
    void set_name(const std::string& name);

    // PlanView
    PlanView& plan_view();
    const PlanView& plan_view() const;

    // LaneSection
    void add_lane_section(LaneSectionPtr section);
    size_t num_lane_sections() const;
    const LaneSection* get_lane_section(size_t index) const;
    const LaneSection* get_lane_section_at(double s) const;

    // 道路链接
    RoadLink& link();
    const RoadLink& link() const;

    double length() const;
};
```

### 3.6 OpenDriveMap - 地图根节点

```cpp
class OpenDriveMap {
public:
    OpenDriveMap() = default;

    void add_road(RoadPtr road);
    size_t num_roads() const;
    const Road* get_road(const std::string& id) const;
    Road* get_road(const std::string& id);

    const std::string& name() const;
    void set_name(const std::string& name);

    const std::string& version() const;    // OpenDRIVE版本
    void set_version(const std::string& version);

    const std::string& geo_reference() const;  // 地理参考
    void set_geo_reference(const std::string& geo_reference);
};
```

---

## 4. 使用示例

### 4.1 创建一个简单道路

```cpp
#include "map_base/open_drive_map.h"
#include "map_base/lane/road.h"
#include "map_base/geometry/line.h"
#include "map_base/geometry/arc.h"

using namespace map_base;

// 创建道路
auto road = std::make_unique<Road>("road_1");
road->set_name("Straight Road with Curve");

// 添加PlanView几何元素
auto& plan_view = road->plan_view();

// 添加直线段 (100米)
plan_view.add_geometry(
    std::make_unique<Line>(0.0, 0.0, 0.0, 0.0, 100.0)
);

// 添加圆弧段 (50米, 曲率0.01)
plan_view.add_geometry(
    std::make_unique<Arc>(100.0, 100.0, 0.0, 0.0, 50.0, 0.01)
);

// 添加车道段
auto lane_section = std::make_unique<LaneSection>(0.0);

// 左侧车道
auto left_lane = std::make_unique<Lane>(-1);
left_lane->set_type(LaneType::kDriving);
left_lane->add_width(std::make_unique<LaneWidth>(0.0, 3.5, 0.0, 0.0, 0.0));
lane_section->add_lane(std::move(left_lane));

// 右侧车道
auto right_lane = std::make_unique<Lane>(1);
right_lane->set_type(LaneType::kDriving);
right_lane->add_width(std::make_unique<LaneWidth>(0.0, 3.5, 0.0, 0.0, 0.0));
lane_section->add_lane(std::move(right_lane));

road->add_lane_section(std::move(lane_section));

// 创建地图并添加道路
auto map = std::make_unique<OpenDriveMap>();
map->set_name("My Map");
map->set_version("1.6");
map->add_road(std::move(road));

// 使用map...
```

### 4.2 查询道路上的点

```cpp
const auto* road = map->get_road("road_1");
if (road) {
    const auto& plan_view = road->plan_view();

    // 获取s=50位置的点
    auto point = plan_view.get_point_at(50.0);
    std::cout << "Point at s=50: (" << point.x() << ", " << point.y() << ")\n";

    // 获取s=50位置的航向角
    auto heading = plan_view.get_heading_at(50.0);
    std::cout << "Heading at s=50: " << heading << " rad\n";

    // 获取s=50位置的曲率
    auto curvature = plan_view.get_curvature_at(50.0);
    std::cout << "Curvature at s=50: " << curvature << "\n";
}
```

---

## 5. 目录结构

```text
src/map_base/
├── CMakeLists.txt
├── geometry/                     # 几何模块（头文件+源文件）
│   ├── geometry.h
│   ├── point2d.h + .cpp
│   ├── pose2d.h + .cpp
│   ├── line.h + .cpp
│   ├── arc.h + .cpp
│   ├── spiral.h + .cpp
│   ├── param_poly3.h + .cpp     # 三次多项式（已重命名）
│   └── plan_view.h + .cpp
├── lane/                         # 车道模块（头文件+源文件）
│   ├── lane.h + .cpp
│   ├── lane_section.h + .cpp
│   └── road.h + .cpp
├── open_drive_map.h + .cpp       # OpenDRIVE地图根类
└── junction.h + .cpp             # 交叉口

src/editor/
├── CMakeLists.txt
├── edit_operation.h + .cpp
├── map_editor.h + .cpp
└── validation_engine.h + .cpp
```

**说明：** 头文件与源文件放在一起，便于编译和依赖管理。

---

## 6. 后续工作

基础设施完成后，将进入后续阶段：

### Phase 2: I/O 能力 (1周)
- XODR文件解析 (XodrReader)
- XODR文件写入 (XodrWriter)
- 文件格式验证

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

