# OpenDRIVE地图编辑器产品需求文档 (PRD)

## 1. 产品概述

### 1.1 产品背景

OpenDRIVE是一种用于描述自动驾驶仿真场景的道路网XML格式标准，广泛应用于CARLA、ESMINI、rFpro等仿真平台。当前业界缺乏功能完整的OpenDRIVE地图编辑工具，工程师通常需要手动编辑XML或使用付费商业软件。

### 1.2 产品定位

开发一个**开源**、**功能完整**的OpenDRIVE地图编辑器，支持：
- 创建新的OpenDRIVE地图
- 编辑现有XODR文件
- 验证地图拓扑正确性
- 导出为标准XODR格式

### 1.3 目标用户

- 自动驾驶仿真工程师
- 高精地图制作人员
- 自动驾驶算法研究人员

---

## 2. 功能需求

### 2.1 核心功能

| 功能 | 优先级 | 说明 |
|------|--------|------|
| 地图可视化 | P0 | 使用Qt显示OpenDRIVE地图，支持缩放、平移、旋转 |
| XODR导入 | P0 | 读取标准OpenDRIVE格式文件 |
| XODR导出 | P0 | 保存为标准OpenDRIVE格式文件 |
| 道路创建/编辑 | P0 | 创建新道路、编辑几何形状 |
| 车道编辑 | P0 | 添加/删除/修改车道、车道宽度、边界类型 |
| 撤销/重做 | P0 | 支持完整的编辑历史 |
| 验证引擎 | P0 | 检查地图拓扑一致性 |
| 交叉口编辑 | P1 | 创建和编辑Junction连接关系 |
| 几何拟合 | P1 | 从控制点拟合ParamPoly3曲线 |

### 2.2 详细功能列表

#### 2.2.1 文件操作

- 新建空白地图
- 打开XODR文件
- 打开JSON项目文件（包含更多编辑元数据）
- 保存为XODR
- 保存为JSON
- 另存为
- 最近文件列表
- 自动保存

#### 2.2.2 视图操作

- 缩放（鼠标滚轮/工具）
- 平移（鼠标中键/工具）
- 旋转视图
- 网格显示/隐藏
- 标尺显示
- 全局视图
- 居中于选定元素

#### 2.2.3 道路编辑

- 创建新道路（绘制几何中心线）
- 编辑几何中心线（拖拽控制点）
- 道路分段（Split）
- 道路连接（Link前驱/后继）
- 删除道路
- 道路属性编辑（ID、名称、类型、速度限制）

#### 2.2.4 车道编辑

- 添加车道段
- 删除车道段
- 添加车道
- 删除车道
- 修改车道宽度
- 修改车道类型（Driving, Shoulder, Sidewalk等）
- 修改车道边界（实线、虚线、双线等）
- 车道链接（前驱/后继）

#### 2.2.5 交叉口编辑

- 创建交叉口
- 添加连接关系
- 删除连接关系
- 编辑连接优先级

#### 2.2.6 辅助功能

- 测量距离
- 测量角度
- 坐标显示
- 吸附到网格
- 吸附到端点

---

## 3. 技术架构

### 3.1 整体架构

```text
┌─────────────────────────────────────────────────────────────────────────────────┐
│                              整体架构                                            │
├─────────────────────────────────────────────────────────────────────────────────┤
│                                                                                 │
│  ┌──────────────────────────────────────────────────────────────────────────┐   │
│  │                              UI 层 (Qt)                                   │   │
│  │  ┌─────────────┐ ┌─────────────┐ ┌─────────────┐ ┌─────────────────────┐ │   │
│  │  │ 主显示窗口   │ │ 道路编辑器  │ │ 车道编辑器  │ │ 路口/连接编辑器     │ │   │
│  │  │ MainWindow  │ │ RoadEditor  │ │ LaneEditor │ │ JunctionEditor      │ │   │
│  │  └─────────────┘ └─────────────┘ └─────────────┘ └─────────────────────┘ │   │
│  └──────────────────────────────────────────────────────────────────────────┘   │
│                                        │                                          │
│                                        ▼                                          │
│  ┌──────────────────────────────────────────────────────────────────────────┐   │
│  │                           核心业务层                                        │   │
│  │  ┌────────────────┐ ┌────────────────┐ ┌────────────────────────────────┐│   │
│  │  │ MapEditor      │ │ GeometryEngine │ │ ValidationEngine              ││   │
│  │  │ (地图编辑核心)  │ │ (几何计算)      │ │ (拓扑验证)                    ││   │
│  │  └────────────────┘ └────────────────┘ └────────────────────────────────┘│   │
│  │  ┌────────────────┐ ┌────────────────┐ ┌────────────────────────────────┐│   │
│  │  │ UndoRedoMgr    │ │ SelectionMgr   │ │ ExportManager                 ││   │
│  │  │ (撤销/重做)     │ │ (选择管理)      │ │ (导出管理)                    ││   │
│  │  └────────────────┘ └────────────────┘ └────────────────────────────────┘│   │
│  └──────────────────────────────────────────────────────────────────────────┘   │
│                                        │                                          │
│                                        ▼                                          │
│  ┌──────────────────────────────────────────────────────────────────────────┐   │
│  │                           数据模型层                                        │   │
│  │  ┌─────────────────────────────────────────────────────────────────────┐ │   │
│  │  │                        OpenDriveMap (地图根)                        │ │   │
│  │  │  ┌─────────────┐ ┌─────────────┐ ┌─────────────┐ ┌───────────────┐ │ │   │
│  │  │  │  Header    │ │   Roads     │ │ Junctions  │ │ Controllers   │ │ │   │
│  │  │  └─────────────┘ └─────────────┘ └─────────────┘ └───────────────┘ │ │   │
│  │  └─────────────────────────────────────────────────────────────────────┘ │   │
│  │                                                                         │   │
│  │  ┌─────────────────────────────────────────────────────────────────────┐ │   │
│  │  │                            Road                                     │ │   │
│  │  │  ┌─────────────┐ ┌─────────────┐ ┌─────────────┐ ┌───────────────┐ │ │   │
│  │  │  │  PlanView   │ │   Lanes     │ │  Objects    │ │  Signals      │ │ │   │
│  │  │  └─────────────┘ └─────────────┘ └─────────────┘ └───────────────┘ │ │   │
│  │  └─────────────────────────────────────────────────────────────────────┘ │   │
│  │                                                                         │   │
│  │  ┌─────────────────────────────────────────────────────────────────────┐ │   │
│  │  │                      Geometry (几何元素基类)                         │ │   │
│  │  │  ┌────────┐ ┌────────┐ ┌────────┐ ┌─────────┐ ┌───────────────┐    │ │   │
│  │  │  │  Line  │ │  Arc  │ │Spiral │ │ Poly3  │ │ ParamPoly3    │    │ │   │
│  │  │  └────────┘ └────────┘ └────────┘ └─────────┘ └───────────────┘    │ │   │
│  │  └─────────────────────────────────────────────────────────────────────┘ │   │
│  └──────────────────────────────────────────────────────────────────────────┘   │
│                                        │                                          │
│                                        ▼                                          │
│  ┌──────────────────────────────────────────────────────────────────────────┐   │
│  │                           I/O 层                                           │   │
│  │  ┌────────────────┐ ┌────────────────┐ ┌────────────────────────────────┐│   │
│  │  │ XodrReader     │ │ XodrWriter     │ │ MapSerializer (JSON)          ││   │
│  │  └────────────────┘ └────────────────┘ └────────────────────────────────┘│   │
│  └──────────────────────────────────────────────────────────────────────────┘   │
│                                                                                 │
└─────────────────────────────────────────────────────────────────────────────────┘
```

### 3.2 核心类设计

#### 3.2.1 几何元素基类

```cpp
// map_base/geometry/geometry.h

namespace map_base {

// 几何元素类型
enum class GeometryType {
  LINE,     // 直线
  ARC,      // 圆弧
  SPIRAL,   // 螺旋线
  POLY3     // 三次多项式
};

// 几何元素基类
class Geometry {
public:
  virtual ~Geometry() = default;

  // 获取几何元素类型
  GeometryType type() const { return type_; }

  // 获取起始位置s坐标
  double s() const { return s_; }

  // 设置起始位置s坐标
  void set_s(double s) { s_ = s; }

  // 获取x坐标（局部坐标系）
  double x() const { return x_; }

  // 获取y坐标（局部坐标系）
  double y() const { return y_; }

  // 获取起始航向角（弧度）
  double heading() const { return heading_; }

  // 获取几何元素长度
  virtual double length() const = 0;

  // 获取在s位置对应的局部坐标点
  virtual common::Point2d GetPoint(double s) const = 0;

  // 获取在s位置对应的航向角
  virtual double GetHeading(double s) const = 0;

  // 获取在s位置对应的曲率
  virtual double GetCurvature(double s) const = 0;

  // 创建一个深拷贝
  virtual std::unique_ptr<Geometry> Clone() const = 0;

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
```

#### 3.2.1.1 直线 (Line)

```cpp
// map_base/geometry/line.h

namespace map_base {

// 直线几何元素
class Line : public Geometry {
public:
  // 构造函数
  Line(double s, double x, double y, double heading, double length);

  double length() const override { return length_; }
  void set_length(double length) { length_ = length; }

  common::Point2d GetPoint(double s) const override;
  double GetHeading(double s) const override;
  double GetCurvature(double s) const override;

  std::unique_ptr<Geometry> Clone() const override;

private:
  double length_ = 0.0;
};

}  // namespace map_base
```

#### 3.2.1.2 圆弧 (Arc)

```cpp
// map_base/geometry/arc.h

namespace map_base {

// 圆弧几何元素
class Arc : public Geometry {
public:
  // 构造函数
  Arc(double s, double x, double y, double heading, double length, double curvature);

  double length() const override { return length_; }
  void set_length(double length) { length_ = length; }

  double curvature() const { return curvature_; }
  void set_curvature(double curvature) { curvature_ = curvature; }

  common::Point2d GetPoint(double s) const override;
  double GetHeading(double s) const override;
  double GetCurvature(double s) const override;

  std::unique_ptr<Geometry> Clone() const override;

private:
  double length_ = 0.0;
  double curvature_ = 0.0;  // 曲率
};

}  // namespace map_base
```

#### 3.2.1.3 螺旋线 (Spiral)

```cpp
// map_base/geometry/spiral.h

namespace map_base {

// 螺旋线几何元素（回旋曲线）
class Spiral : public Geometry {
public:
  // 构造函数
  Spiral(double s, double x, double y, double heading, double length,
         double curv_start, double curv_end);

  double length() const override { return length_; }
  void set_length(double length) { length_ = length; }

  double curv_start() const { return curv_start_; }
  double curv_end() const { return curv_end_; }
  void set_curv_start(double curv_start) { curv_start_ = curv_start; }
  void set_curv_end(double curv_end) { curv_end_ = curv_end; }

  common::Point2d GetPoint(double s) const override;
  double GetHeading(double s) const override;
  double GetCurvature(double s) const override;

  std::unique_ptr<Geometry> Clone() const override;

private:
  // 计算螺旋线的曲率
  double ComputeCurvature(double s) const;

  double length_ = 0.0;
  double curv_start_ = 0.0;  // 起始曲率
  double curv_end_ = 0.0;    // 结束曲率
};

}  // namespace map_base
```

#### 3.2.5 参数化三次多项式 (ParamPoly3)

```cpp
// map_base/geometry/param_poly3.h

namespace map_base {

// 参数多项式范围类型
enum class Poly3Range {
  ARC_LENGTH,    // p 从 0 到 geometry length
  NORMALIZED      // p 从 0 到 1
};

// 参数化三次多项式几何元素
class ParamPoly3 : public Geometry {
public:
  // 构造函数
  ParamPoly3(double s, double x, double y, double heading, double length,
         double aU, double bU, double cU, double dU,
         double aV = 0.0, double bV = 0.0, double cV = 0.0, double dV = 0.0,
         Poly3Range range = Poly3Range::ARC_LENGTH);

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

  common::Point2d GetPoint(double s) const override;
  double GetHeading(double s) const override;
  double GetCurvature(double s) const override;

  std::unique_ptr<Geometry> Clone() const override;

private:
  // 将s坐标转换为p参数
  double SToP(double s) const;

  // 计算U坐标
  double CalcU(double p) const;

  // 计算V坐标
  double CalcV(double p) const;

  // 计算dU/dp
  double CalcDu(double p) const;

  // 计算dV/dp
  double CalcDv(double p) const;

  // 计算d2U/dp2
  double CalcDdu(double p) const;

  // 计算d2V/dp2
  double CalcDdv(double p) const;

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

  Poly3Range range_ = Poly3Range::ARC_LENGTH;
};

}  // namespace map_base
```

#### 3.2.2 PlanView - 道路几何中心线

```cpp
// map_base/plan_view.h

namespace map_base {

class PlanView {
public:
  PlanView() = default;
  
  // 添加几何元素（自动计算累计长度）
  void AddGeometry(std::unique_ptr<common::Geometry> geometry);
  
  // 获取几何元素数量
  size_t GetNumGeometries() const { return geometries_.size(); }
  
  // 获取第i个几何元素
  const common::Geometry* GetGeometry(size_t i) const;
  
  // 获取总长度
  double GetLength() const;
  
  // 在全局s位置计算坐标
  common::Point2d GetPoint(double globalS) const;
  
  // 在全局s位置计算姿态
  common::Pose2d GetPose(double globalS) const;
  
  // 在全局s位置计算航向角
  double GetHeading(double globalS) const;
  
  // 在全局s位置计算曲率
  double GetCurvature(double globalS) const;
  
  // 射线查询：找到指定点最近的参数s和局部偏移
  std::pair<double, double> FindNearestS(const common::Point2d& point) const;
  
  // 序列化
  std::string ToXml() const;
  
  // 反序列化（解析XML）
  bool FromXml(const pugi::xml_node& node);
  
private:
  std::vector<std::unique_ptr<common::Geometry>> geometries_;
  std::vector<double> accumulated_lengths_;  // 累计长度
};

} // namespace map_base
```

#### 3.2.3 LaneSection & Lane - 车道

```cpp
// map_base/lane_section.h

namespace map_base {

enum class LaneType {
  NONE,       // 中心车道（不参与交通）
  DRIVING,    // 行驶车道
  STOPPING,    // 停车车道
  SHOULDER,    // 路肩
  BIKING,      // 自行车道
  SIDEWALK,    // 人行道
  BORDER,      // 边界
  RESTRICTED,  // 限制使用
  PARKING      // 停车
};

enum class LaneRoadMarkType {
  NONE,
  SOLID,
  BROKEN,
  SOLID_SOLID,
  SOLID_BROKEN,
  BROKEN_SOLID,
  BROKEN_BROKEN
};

// 车道边界（可包含多个record）
class LaneBoundary {
public:
  LaneBoundary() = default;
  
  void SetType(LaneRoadMarkType type) { type_ = type; }
  void SetWidth(double width) { width_ = width; }
  void SetOffset(double offset) { offset_ = offset; }
  
  LaneRoadMarkType GetType() const { return type_; }
  double GetWidth() const { return width_; }
  double GetOffset() const { return offset_; }
  
  std::string ToXml() const;
  
private:
  LaneRoadMarkType type_ = LaneRoadMarkType::BROKEN;
  double width_ = 0.0;     // 边界宽度
  double offset_ = 0.0;    // 相对于参考线的偏移
};

// 车道
class Lane {
public:
  using LaneId = std::tuple<int64_t, int64_t, int64_t>;  // (road_id, section_id, lane_id)
  
  Lane() = default;
  Lane(int64_t road_id, int64_t section_id, int64_t lane_id);
  
  // ID
  LaneId GetId() const { return id_; }
  int64_t GetLaneId() const { return std::get<2>(id_); }
  
  // 车道类型
  void SetLaneType(LaneType type) { lane_type_ = type; }
  LaneType GetLaneType() const { return lane_type_; }
  
  // 车道宽度（可分段）
  void AddWidthRecord(double sOffset, double width, double innerOffset = 0, double outerOffset = 0);
  double GetWidth(double s) const;
  
  // 边界
  void SetLeftBoundary(std::unique_ptr<LaneBoundary> boundary);
  void SetRightBoundary(std::unique_ptr<LaneBoundary> boundary);
  const LaneBoundary* GetLeftBoundary() const { return left_boundary_.get(); }
  const LaneBoundary* GetRightBoundary() const { return right_boundary_.get(); }
  
  // 前驱/后继
  void AddPredecessor(int64_t roadId, int64_t laneId);
  void AddSuccessor(int64_t roadId, int64_t laneId);
  
  // 计算车道中心线
  std::vector<common::Pose2d> SampleCenterline(double step = 1.0) const;
  
  // 计算车道边界
  std::vector<common::Pose2d> SampleLeftBoundary(double step = 1.0) const;
  std::vector<common::Pose2d> SampleRightBoundary(double step = 1.0) const;
  
  std::string ToXml() const;
  
private:
  LaneId id_;
  LaneType lane_type_ = LaneType::DRIVING;
  
  // 宽度记录: sOffset -> WidthInfo
  struct WidthRecord {
    double sOffset;
    double width;
    double innerOffset;
    double outerOffset;
  };
  std::vector<WidthRecord> width_records_;
  
  std::unique_ptr<LaneBoundary> left_boundary_;
  std::unique_ptr<LaneBoundary> right_boundary_;
  
  // 连接关系
  std::vector<std::pair<int64_t, int64_t>> predecessors_;  // (roadId, laneId)
  std::vector<std::pair<int64_t, int64_t>> successors_;
};

// 车道段
class LaneSection {
public:
  LaneSection() = default;
  explicit LaneSection(double s);
  
  double GetS() const { return s_; }
  double GetLength() const { return length_; }
  void SetLength(double length) { length_ = length; }
  
  // 车道操作
  void AddLane(std::unique_ptr<Lane> lane);
  Lane* GetLane(int64_t laneId);
  const Lane* GetLane(int64_t laneId) const;
  void RemoveLane(int64_t laneId);
  
  // 遍历所有车道
  const std::vector<std::unique_ptr<Lane>>& GetLanes() const { return lanes_; }
  
  std::string ToXml() const;
  
private:
  double s_ = 0.0;           // 起始s
  double length_ = 0.0;      // 长度
  
  // 车道: lane_id -> Lane (lane_id可正可负，0为中心车道)
  std::vector<std::unique_ptr<Lane>> lanes_;
};

} // namespace map_base
```

#### 3.2.4 Road - 道路

```cpp
// map_base/road.h

namespace map_base {

class Road {
public:
  Road() = default;
  Road(int64_t id, std::string name = "");
  
  // 基本信息
  int64_t GetId() const { return id_; }
  void SetId(int64_t id) { id_ = id; }
  const std::string& GetName() const { return name_; }
  void SetName(const std::string& name) { name_ = name; }
  
  // PlanView
  PlanView& GetPlanView() { return plan_view_; }
  const PlanView& GetPlanView() const { return plan_view_; }
  
  // 车道
  void AddLaneSection(std::unique_ptr<LaneSection> section);
  LaneSection* GetLaneSection(double s);
  const std::vector<std::unique_ptr<LaneSection>>& GetLaneSections() const;
  
  // 链接
  void SetPredecessor(int64_t roadId, std::string elementType = "road");
  void SetSuccessor(int64_t roadId, std::string elementType = "road");
  const std::pair<int64_t, std::string>& GetPredecessor() const;
  const std::pair<int64_t, std::string>& GetSuccessor() const;
  
  // 道路类型（速度限制等）
  void AddRoadType(double s, std::string type, double speed);
  
  // 采样
  std::vector<common::Pose2d> SampleReferenceLine(double step = 1.0) const;
  
  // 序列化
  std::string ToXml() const;
  
private:
  int64_t id_ = 0;
  std::string name_;
  
  PlanView plan_view_;
  std::vector<std::unique_ptr<LaneSection>> lane_sections_;
  
  // 链接
  std::pair<int64_t, std::string> predecessor_;   // (roadId, elementType)
  std::pair<int64_t, std::string> successor_;
  
  // 道路类型记录
  struct RoadType {
    double s;
    std::string type;
    double speed;  // m/s
  };
  std::vector<RoadType> road_types_;
};

} // namespace map_base
```

#### 3.2.5 OpenDriveMap - 地图根

```cpp
// map_base/open_drive_map.h

namespace map_base {

class Junction {
public:
  Junction() = default;
  Junction(int64_t id, std::string name);
  
  int64_t GetId() const { return id_; }
  const std::string& GetName() const { return name_; }
  
  void AddConnection(...);  // 添加连接关系
  const std::vector<Connection>& GetConnections() const;
  
  std::string ToXml() const;
  
private:
  int64_t id_;
  std::string name_;
  std::vector<Connection> connections_;
};

class OpenDriveMap {
public:
  OpenDriveMap() = default;
  explicit OpenDriveMap(std::string name);
  
  // Header
  struct Header {
    std::string revMajor = "1";
    std::string revMinor = "4";
    std::string name;
    std::string version;
    std::string date;
    double north = 0, south = 0, east = 0, west = 0;
    std::string vendor;
    double xOffset = 0, yOffset = 0, zOffset = 0;
    double headingOffset = 0;
  };
  
  Header& GetHeader() { return header_; }
  const Header& GetHeader() const { return header_; }
  
  // 道路
  void AddRoad(std::unique_ptr<Road> road);
  Road* GetRoad(int64_t id);
  const Road* GetRoad(int64_t id) const;
  std::vector<Road*> GetAllRoads();
  const std::vector<std::unique_ptr<Road>>& GetRoads() const { return roads_; }
  void RemoveRoad(int64_t id);
  
  // 交叉口
  void AddJunction(std::unique_ptr<Junction> junction);
  Junction* GetJunction(int64_t id);
  const std::vector<std::unique_ptr<Junction>>& GetJunctions() const { return junctions_; }
  
  // 控制器
  void AddController(...);
  
  // 地理参考
  void SetGeoReference(const std::string& geoRef);
  const std::string& GetGeoReference() const { return geo_reference_; }
  
  // 文件操作
  bool LoadFromFile(const std::string& filePath);
  bool SaveToFile(const std::string& filePath) const;
  
  // 验证
  ValidationResult Validate() const;
  
private:
  Header header_;
  std::vector<std::unique_ptr<Road>> roads_;
  std::vector<std::unique_ptr<Junction>> junctions_;
  std::vector<Controller> controllers_;
  std::string geo_reference_;
  
  // ID索引
  std::unordered_map<int64_t, Road*> road_index_;
  std::unordered_map<int64_t, Junction*> junction_index_;
};

} // namespace map_base
```

### 3.3 编辑器核心类

```cpp
// editor/map_editor.h

namespace editor {

// 编辑操作基类
class EditOperation {
public:
  virtual ~EditOperation() = default;
  virtual void Execute(OpenDriveMap* map) = 0;
  virtual void Undo(OpenDriveMap* map) = 0;
  virtual std::string GetDescription() const = 0;
};

// 添加道路
class AddRoadOperation : public EditOperation {
public:
  AddRoadOperation(std::unique_ptr<Road> road);
  
  void Execute(OpenDriveMap* map) override;
  void Undo(OpenDriveMap* map) override;
  std::string GetDescription() const override { return "Add Road"; }
  
private:
  std::unique_ptr<Road> road_;
  int64_t road_id_;
};

// 修改道路几何
class ModifyRoadGeometryOperation : public EditOperation {
public:
  ModifyRoadGeometryOperation(int64_t roadId, 
                               std::unique_ptr<PlanView> newPlanView);
  
  void Execute(OpenDriveMap* map) override;
  void Undo(OpenDriveMap* map) override;
  std::string GetDescription() const override { return "Modify Road Geometry"; }
  
private:
  int64_t road_id_;
  std::unique_ptr<PlanView> new_plan_view_;
  std::unique_ptr<PlanView> old_plan_view_;
};

// 地图编辑器
class MapEditor {
public:
  MapEditor();
  
  // 地图操作
  void SetMap(std::shared_ptr<map_base::OpenDriveMap> map);
  std::shared_ptr<map_base::OpenDriveMap> GetMap() const { return map_; }
  
  // 编辑操作
  void ExecuteOperation(std::unique_ptr<EditOperation> operation);
  void Undo();
  void Redo();
  bool CanUndo() const { return undo_stack_.size() > 0; }
  bool CanRedo() const { return redo_stack_.size() > 0; }
  
  // 选择管理
  enum class SelectableType {
    ROAD, LANE, JUNCTION, LANE_SECTION, OBJECT, SIGNAL
  };
  
  struct Selection {
    SelectableType type;
    int64_t id;
  };
  
  void Select(const Selection& sel);
  void ClearSelection();
  const std::vector<Selection>& GetSelection() const { return selection_; }
  
  // 验证
  map_base::ValidationResult Validate() const;
  
  // 导出
  bool ExportToXodr(const std::string& path) const;
  bool ExportToJson(const std::string& path) const;
  
signals:
  void MapChanged();
  void SelectionChanged();
  void OperationExecuted(const std::string& description);
  
private:
  std::shared_ptr<map_base::OpenDriveMap> map_;
  
  // 撤销/重做栈
  std::vector<std::unique_ptr<EditOperation>> undo_stack_;
  std::vector<std::unique_ptr<EditOperation>> redo_stack_;
  
  // 选择
  std::vector<Selection> selection_;
};

} // namespace editor
```

---

## 4. 几何计算引擎

```cpp
// common/geometry/geometry_engine.h

namespace common {

class GeometryEngine {
public:
  // 从控制点拟合ParamPoly3
  static std::unique_ptr<ParamPoly3Geometry> FitParamPoly3(
      const std::vector<Pose2d>& controlPoints,
      double length,
      FitMethod method = FitMethod::HERMITE);
  
  // 从离散点拟合ParamPoly3（最小二乘）
  static std::unique_ptr<ParamPoly3Geometry> FitParamPoly3FromPoints(
      const std::vector<Point2d>& points,
      FitMethod method = FitMethod::LEAST_SQUARES);
  
  // 计算两条曲线的偏差
  static double CalculateDeviation(
      const Geometry* geom1, 
      const Geometry* geom2,
      double step = 0.5);
  
  // 曲线平滑（Catmull-Rom样条）
  static std::vector<Pose2d> SmoothCurve(
      const std::vector<Pose2d>& points,
      double tension = 0.5);
  
  // 弧长参数化
  static std::vector<double> ComputeArcLengths(
      const std::vector<Point2d>& points);
  
  // 重新参数化为弧长
  static std::vector<Point2d> ReparameterizeByArcLength(
      const std::vector<Point2d>& points);
  
  // 曲线段连接（C1连续）
  static std::pair<Geometry*, Geometry*> ConnectCurvesC1(
      const Geometry* curve1,
      const Geometry* curve2,
      const Pose2d& connectionPose);
};

} // namespace common
```

---

## 5. 验证引擎

```cpp
// editor/validation_engine.h

namespace editor {

struct ValidationError {
  enum class Severity { INFO, WARNING, ERROR };
  
  Severity severity;
  std::string message;
  std::string location;  // e.g., "Road:1/LaneSection:0/Lane:1"
  std::string code;      // e.g., "E001", "W002"
};

class ValidationEngine {
public:
  struct ValidationResult {
    std::vector<ValidationError> errors;
    std::vector<ValidationError> warnings;
    std::vector<ValidationError> infos;
    
    bool IsOk() const { return errors.empty(); }
    int GetErrorCount() const { return errors.size(); }
    int GetWarningCount() const { return warnings.size(); }
  };
  
  // 完整验证
  ValidationResult Validate(const map_base::OpenDriveMap& map);
  
  // 单项验证
  ValidationResult ValidateRoad(const map_base::Road& road);
  ValidationResult ValidateLaneConnectivity(const map_base::Road& road);
  ValidationResult ValidateJunction(const map_base::Junction& junction);
  ValidationResult ValidateGeometry(const map_base::PlanView& planView);
};

} // namespace editor
```

---

## 6. 导入/导出

### 6.1 支持的文件格式

| 格式 | 类型 | 支持版本 | 说明 |
|------|------|----------|------|
| `.xodr` | OpenDRIVE XML | 1.2 - 1.6 | 标准OpenDRIVE格式 |
| `.json` | JSON | - | 自定义JSON格式，便于程序处理 |

### 6.2 导入功能

```cpp
// map_io/xodr_reader.h

namespace map_io {

class XodrReader {
public:
  // 读取XODR文件
  std::unique_ptr<map_base::OpenDriveMap> Read(const std::string& filePath);
  
  // 从字符串读取
  std::unique_ptr<map_base::OpenDriveMap> ReadFromString(const std::string& xmlContent);
  
  // 错误信息
  const std::string& GetLastError() const { return lastError_; }
  
private:
  std::string lastError_;
};

} // namespace map_io
```

### 6.3 导出功能

```cpp
// map_io/xodr_writer.h

namespace map_io {

class XodrWriter {
public:
  // 写入XODR文件
  bool Write(const map_base::OpenDriveMap& map, const std::string& filePath);
  
  // 写入到字符串
  std::string WriteToString(const map_base::OpenDriveMap& map);
  
  // 选项
  void SetPrettyPrint(bool prettyPrint) { prettyPrint_ = prettyPrint; }
  void SetVersion(const std::string& version) { version_ = version; }
  
private:
  bool prettyPrint_ = true;
  std::string version_ = "1.4";
};

} // namespace map_io
```

---

## 7. UI 设计

### 7.1 主窗口布局

```text
┌─────────────────────────────────────────────────────────────────────────────┐
│  菜单栏: 文件 | 编辑 | 视图 | 工具 | 帮助                                      │
├─────────────────────────────────────────────────────────────────────────────┤
│  工具栏: [打开] [保存] [撤销] [重做] | [选择] [平移] [缩放] | [添加道路] [添加车道] │
├──────────┬───────────────────────────────────────────────────┬──────────────┤
│          │                                                   │              │
│  道路树   │                                                   │   属性面板   │
│          │                                                   │              │
│  ├ Road 1 │           主显示区域                              │  ID: 1      │
│  │  ├ Sec │           (地图视图)                              │  Name:      │
│  │  │  -1 │                                                   │  Length:    │
│  │  │   1 │                                                   │              │
│  │  └ Sec │                                                   │  ─────────  │
│  └ Road 2 │                                                   │  PlanView   │
│          │                                                   │  Lanes: 3   │
│          │                                                   │  Objects: 0 │
│          │                                                   │              │
├──────────┴───────────────────────────────────────────────────┴──────────────┤
│  状态栏: 当前工具: 选择 | 缩放: 100% | 坐标: (100, 200) | 已选择: Road:1     │
└─────────────────────────────────────────────────────────────────────────────┘
```

### 7.2 编辑工具

| 工具 | 功能 | 快捷键 |
|------|------|--------|
| SelectTool | 选择道路/车道/路口 | V |
| PanTool | 平移视图 | H / 鼠标中键 |
| ZoomTool | 缩放视图 | Z / 滚轮 |
| MovePointTool | 拖拽控制点 | M |
| AddRoadTool | 绘制新道路 | R |
| AddLaneTool | 添加车道 | L |
| SplitTool | 分割道路/车道 | S |
| ConnectTool | 连接道路 | C |
| MeasureTool | 测量距离/角度 | Ctrl+M |

---

## 8. 文件结构

```text
opendrive_editor/
├── CMakeLists.txt
├── README.md
│
├── src/
│   ├── map_base/                         # 地图数据模型库
│   │   ├── CMakeLists.txt
│   │   ├── geometry/                     # 几何元素（头文件+源文件）
│   │   │   ├── geometry.h               # 几何元素基类
│   │   │   ├── line.h + .cpp            # 直线
│   │   │   ├── arc.h + .cpp             # 圆弧
│   │   │   ├── spiral.h + .cpp          # 螺旋线
│   │   │   ├── param_poly3.h + .cpp     # 参数多项式曲线
│   │   │   ├── plan_view.h + .cpp       # 道路几何中心线
│   │   │   ├── point2d.h + .cpp         # 2D点
│   │   │   └── pose2d.h + .cpp          # 2D姿态
│   │   ├── lane/                        # 车道模型（头文件+源文件）
│   │   │   ├── road.h + .cpp            # 道路
│   │   │   ├── lane_section.h + .cpp   # 车道段
│   │   │   └── lane.h + .cpp            # 车道
│   │   ├── open_drive_map.h + .cpp      # 地图根
│   │   └── junction.h + .cpp             # 交叉口
│   │
│   ├── map_io/                           # 地图I/O库
│   │   ├── CMakeLists.txt
│   │   ├── xodr_reader.h + .cpp          # XODR读取
│   │   ├── xodr_writer.h + .cpp         # XODR写入
│   │   └── xodr_validator.h + .cpp      # 验证器
│   │
│   ├── editor/                           # 编辑器核心库
│   │   ├── CMakeLists.txt
│   │   ├── map_editor.h + .cpp          # 地图编辑器
│   │   ├── edit_operation.h + .cpp      # 编辑操作（命令模式）
│   │   └── validation_engine.h + .cpp    # 验证引擎
│   │
│   ├── display/                          # Qt显示/UI库
│   │   ├── CMakeLists.txt
│   │   ├── main_window/                 # 主窗口
│   │   │   ├── main_window.h + .cpp + .ui
│   │   ├── widgets/                     # 通用部件
│   │   │   ├── map_view.h + .cpp        # 地图视图
│   │   │   ├── map_graphics_view.h + .cpp  # 图形视图
│   │   │   ├── road_tree_widget.h + .cpp   # 道路树
│   │   │   └── property_panel.h + .cpp    # 属性面板
│   │   └── dialogs/                     # 对话框
│   │       ├── road_editor_dialog.h + .cpp + .ui
│   │       └── lane_editor_dialog.h + .cpp + .ui
│   │
│   ├── map_test.cpp                      # 地图数据模型测试程序
│   └── ui_main.cpp                       # UI主程序
│
├── third_party/                          # 第三方库
│   └── pugixml/                         # XML解析库
│
└── test/                                 # 测试
    └── ...
```

**说明：**
- 头文件(.h)和源文件(.cpp)放在一起，便于管理和编译
- UI文件(.ui)与对应的窗口代码放在一起
- 模块化设计：map_base → map_io → editor → display 层层依赖
- 可执行文件：`opendrive_map_test`（测试）、`opendrive_editor_ui`（编辑器）

---

## 9. 实施路线

### Phase 1: 基础设施 (2周)

| 任务 | 描述 | 预计工时 |
|------|------|----------|
| 1.1 | 项目搭建（CMake、目录结构） | 1天 |
| 1.2 | 基础类型定义（Point2d, Pose2d） | 1天 |
| 1.3 | 几何元素基类与实现 | 3天 |
| 1.4 | PlanView实现 | 2天 |
| 1.5 | Lane/LaneSection/Road实现 | 3天 |
| 1.6 | OpenDriveMap根类 | 2天 |

### Phase 2: I/O 能力 (1周)

| 任务 | 描述 | 预计工时 |
|------|------|----------|
| 2.1 | XodrReader实现 | 3天 |
| 2.2 | XodrWriter实现 | 3天 |
| 2.3 | 文件格式验证 | 1天 |

### Phase 3: 编辑核心 (2周)

| 任务 | 描述 | 预计工时 |
|------|------|----------|
| 3.1 | MapEditor + 撤销/重做 | 3天 |
| 3.2 | EditOperation实现 | 3天 |
| 3.3 | ValidationEngine | 2天 |
| 3.4 | SelectionManager | 2天 |

### Phase 4: UI 功能 (3周)

| 任务 | 描述 | 预计工时 |
|------|------|----------|
| 4.1 | 主窗口 + 道路树 | 3天 |
| 4.2 | 属性面板 | 2天 |
| 4.3 | 地图视图（渲染） | 4天 |
| 4.4 | 道路编辑器对话框 | 3天 |
| 4.5 | 车道编辑器对话框 | 3天 |
| 4.6 | 交叉口编辑器 | 2天 |

### Phase 5: 高级功能 (2周)

| 任务 | 描述 | 预计工时 |
|------|------|----------|
| 5.1 | 交互式几何编辑 | 4天 |
| 5.2 | 道路/车道连接工具 | 3天 |
| 5.3 | 验证规则完善 | 2天 |
| 5.4 | 性能优化 | 3天 |

---

## 10. 测试策略

### 10.1 测试框架

- **Google Test (gtest)** - 单元测试框架
- **Google Mock (gmock)** - Mock对象框架
- **Google Benchmark** - 性能基准测试

### 10.2 测试组织

```text
tests/
├── CMakeLists.txt
│
├── common/                           # 公共库测试
│   ├── geometry/
│   │   ├── test_line_geometry.cc
│   │   ├── test_arc_geometry.cc
│   │   ├── test_parampoly3_geometry.cc
│   │   └── test_geometry_engine.cc
│   └── test_point.cc
│
├── map_base/                         # 数据模型测试
│   ├── test_plan_view.cc
│   ├── test_lane.cc
│   ├── test_road.cc
│   └── test_open_drive_map.cc
│
├── map_io/                           # I/O测试
│   ├── test_xodr_reader.cc
│   ├── test_xodr_writer.cc
│   └── fixtures/                     # 测试用XODR文件
│
└── editor/                           # 编辑器测试
    ├── test_map_editor.cc
    ├── test_edit_operations.cc
    └── test_undo_redo.cc
```

### 10.3 覆盖率目标

| 模块 | 最低覆盖率 |
|------|----------|
| common (几何计算) | 90% |
| map_base (数据模型) | 85% |
| map_io (I/O) | 90% |
| editor (编辑器) | 80% |
| **整体** | **85%** |

---

## 11. 第三方依赖

### 11.1 核心依赖

| 库 | 版本 | 用途 | License |
|----|------|------|---------|
| **Qt** | 5.15 | UI框架 | LGPL-3.0 |
| **pugixml** | 1.13+ | XML解析/生成 | MIT |
| **Eigen** | 3.4+ | 线性代数、矩阵运算 | MPL-2.0 |

### 11.2 测试依赖

| 库 | 版本 | 用途 |
|----|------|------|
| **Google Test** | 1.12+ | 单元测试框架 |
| **Google Benchmark** | 1.7+ | 性能基准测试 |

### 11.3 平台支持

| 平台 | Qt | 编译器 | 状态 |
|------|-----|--------|------|
| **Linux** | Qt 5.15 | GCC 11+ | 支持 |

---

## 12. 关键设计决策

### 12.1 编辑器架构选择

采用 **Command Pattern** + **Undo/Redo Stack**：
- 每个编辑操作封装为一个 `EditOperation`
- 操作执行后压入Undo栈
- 支持任意层级撤销

---

## 13. 总结

本方案的核心设计目标：

1. **独立数据模型** - 摆脱对外部库的强依赖
2. **完整几何表示** - 支持OpenDRIVE所有几何类型
3. **双向I/O** - 不仅能读取XODR，还能保存修改
4. **撤销/重做** - 完整的编辑历史支持
5. **拓扑验证** - 自动检查地图一致性
6. **模块化设计** - UI、编辑逻辑、数据模型解耦

实施后，地图编辑器将具备完整的创建、编辑、验证、保存能力，满足自动驾驶仿真工程师的日常需求。

---

## 14. 待补充内容

以下内容在本版本PRD中尚未涵盖，可在后续迭代中逐步实现：

### 14.1 纵断面（Elevation Profile）

OpenDRIVE中的道路纵断面是重要组成部分，当前文档缺失以下内容：

- **道路高程（elevation）** - 道路在s位置的z值变化
- **超高（superelevation）** - 弯道横向倾斜
- **横坡（crossfall）** - 路面横向坡度

这些元素对于真实道路建模非常重要，建议后续版本添加对应的数据模型和编辑器。

### 14.2 Objects和Signals

当前文档对Objects和Signals提及较少，建议补充：

| 元素 | 包含内容 |
|------|----------|
| **Objects** | 护栏、路灯、标志牌、植被、建筑、障碍物等 |
| **Signals** | 限速标志、停止标志、让行标志、红绿灯等 |
| **RoadMark** | 路面标线详细类型 |

### 14.3 坐标系统

建议补充：

- 坐标系统枚举（本地坐标系、WGS84经纬度、UTM等）
- GeoReference字符串解析和转换
- 与CARLA、ESMINI等仿真工具的坐标兼容性处理

### 14.4 性能优化

大地图场景（10km+）需要考虑：

- 分块加载/渐进式加载
- 视口裁剪（只渲染可见区域）
- 增量更新而非全量重算
- LOD（多细节层次）渲染策略

### 14.5 编辑功能扩展

建议后续添加的编辑操作：

| 操作 | 说明 |
|------|------|
| DeleteRoadOperation | 删除道路 |
| AddLaneSectionOperation | 添加车道段 |
| ModifyLaneWidthOperation | 修改车道宽度 |
| ConnectRoadsOperation | 道路连接 |
| SplitRoadOperation | 道路分割 |
| MergeRoadsOperation | 道路合并 |

建议后续添加的编辑工具：

| 工具 | 说明 |
|------|------|
| BezierTool | 绘制更灵活的道路曲线 |
| OffsetTool | 偏移复制道路 |
| ExtendTool | 延长现有道路 |
| SnapTool | 吸附到端点/交叉点 |
| FillTool | 自动填充车道 |

### 14.6 验证规则细化

当前ValidationEngine只有框架，建议补充具体验证规则：

| 规则代码 | 说明 |
|----------|------|
| V001 | 几何元素连续性（C0/C1/C2） |
| V002 | 曲线不自交 |
| V003 | 曲率连续（无突变） |
| V004 | 几何元素长度>0 |
| V101 | 车道宽度>0 |
| V102 | 车道段无重叠 |
| V103 | 车道链接关系正确 |
| V201 | 前驱/后继道路存在 |
| V202 | 路口连接完整性 |
| V203 | 无孤立道路 |

### 14.7 用户体验增强

建议补充的辅助功能：

- **网格对齐** - 方便精确编辑
- **测量工具** - 距离、角度、曲率测量
- **快速定位** - 跳转到指定坐标/道路ID
- **自动保存** - 防止数据丢失
- **最近文件** - 快速打开历史文件

### 14.8 格式扩展

当前版本支持XODR和JSON，建议后续考虑：

- **导入**：OpenDRIVE全版本兼容（1.2-1.6自动转换）
- **导出**：OSM（OpenStreetMap路网格式）
- **导出**：OpenSCENARIO（场景库格式）

---

*本文档将根据项目进展持续更新。*
