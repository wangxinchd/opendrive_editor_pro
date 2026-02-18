#include <iostream>

#include "geometry/line.h"
#include "geometry/arc.h"
#include "geometry/plan_view.h"
#include "geometry/param_poly3.h"
#include "lane/road.h"
#include "lane/lane.h"
#include "lane/lane_section.h"
#include "open_drive_map.h"
#include "xodr_reader.h"
#include "xodr_writer.h"
#include "xodr_validator.h"
#include "editor/map_editor.h"
#include "editor/validation_engine.h"

using namespace map_base;

int main() {
    std::cout << "=== OpenDRIVE Map Base Test ===" << std::endl;

    // 创建一个简单的道路
    auto road = std::make_unique<Road>("road_1");
    road->set_name("Test Road");

    // 添加PlanView几何元素
    auto& plan_view = road->plan_view();
    plan_view.add_geometry(std::make_unique<Line>(0.0, 0.0, 0.0, 0.0, 100.0));
    std::cout << "Added Line geometry, length: " << plan_view.length() << std::endl;

    // 添加圆弧
    plan_view.add_geometry(std::make_unique<Arc>(100.0, 100.0, 0.0, 0.0, 50.0, 0.01));
    std::cout << "Added Arc geometry, total length: " << plan_view.length() << std::endl;

    // 获取一些点
    auto pt0 = plan_view.get_point_at(0.0);
    auto pt50 = plan_view.get_point_at(50.0);
    auto pt100 = plan_view.get_point_at(100.0);
    auto pt150 = plan_view.get_point_at(150.0);

    std::cout << "Point at s=0: (" << pt0.x() << ", " << pt0.y() << ")" << std::endl;
    std::cout << "Point at s=50: (" << pt50.x() << ", " << pt50.y() << ")" << std::endl;
    std::cout << "Point at s=100: (" << pt100.x() << ", " << pt100.y() << ")" << std::endl;
    std::cout << "Point at s=150: (" << pt150.x() << ", " << pt150.y() << ")" << std::endl;

    // 添加车道段
    auto lane_section = std::make_unique<LaneSection>(0.0);

    // 添加中心车道（必须有）
    auto center_lane = std::make_unique<Lane>(0);
    center_lane->set_type(LaneType::kDriving);
    lane_section->add_lane(std::move(center_lane));

    // 添加左侧车道
    auto left_lane = std::make_unique<Lane>(-1);
    left_lane->set_type(LaneType::kDriving);
    left_lane->add_width(std::make_unique<LaneWidth>(0.0, 3.5, 0.0, 0.0, 0.0));
    lane_section->add_lane(std::move(left_lane));

    // 添加右侧车道
    auto right_lane = std::make_unique<Lane>(1);
    right_lane->set_type(LaneType::kDriving);
    right_lane->add_width(std::make_unique<LaneWidth>(0.0, 3.5, 0.0, 0.0, 0.0));
    lane_section->add_lane(std::move(right_lane));

    road->add_lane_section(std::move(lane_section));

    std::cout << "Road length: " << road->length() << std::endl;
    std::cout << "Lane sections: " << road->num_lane_sections() << std::endl;

    // 创建OpenDriveMap
    auto map = std::make_unique<OpenDriveMap>();
    map->set_name("Test Map");
    map->set_version("1.6");
    map->add_road(std::move(road));

    std::cout << "Map name: " << map->name() << std::endl;
    std::cout << "Map version: " << map->version() << std::endl;
    std::cout << "Number of roads: " << map->num_roads() << std::endl;

    // 测试XODR写入
    std::cout << "\n=== Testing XODR Writer ===" << std::endl;
    XodrWriter writer;
    std::string xodr_content = writer.write_to_string(*map);
    std::cout << "Generated XODR:\n" << xodr_content << std::endl;

    // 保存到临时文件
    const char* temp_file = "/tmp/test_output.xodr";
    if (writer.write(*map, temp_file)) {
        std::cout << "XODR written to " << temp_file << std::endl;
    } else {
        std::cout << "Failed to write XODR: " << writer.error_message() << std::endl;
    }

    // 测试读取自己生成的XODR
    std::cout << "\n=== Testing Roundtrip: Read Generated XODR ===" << std::endl;
    XodrReader roundtrip_reader;
    auto roundtrip_map = roundtrip_reader.read(temp_file);
    if (roundtrip_map) {
        std::cout << "Roundtrip successful!" << std::endl;
        std::cout << "Loaded roads: " << roundtrip_map->num_roads() << std::endl;
        if (roundtrip_map->num_roads() > 0) {
            const auto* rt_road = roundtrip_map->get_road(0);
            if (rt_road) {
                std::cout << "Road id: " << rt_road->id() << std::endl;
                std::cout << "Road name: " << rt_road->name() << std::endl;
                std::cout << "Lane sections: " << rt_road->num_lane_sections() << std::endl;
            }
        }
    } else {
        std::cout << "Roundtrip failed: " << roundtrip_reader.error_message() << std::endl;
    }

    // 测试XODR验证
    std::cout << "\n=== Testing XODR Validator ===" << std::endl;
    XodrValidator validator;
    auto errors = validator.validate(*map);
    std::cout << "Validation errors: " << validator.error_count() << std::endl;
    std::cout << "Validation warnings: " << validator.warning_count() << std::endl;
    for (const auto& err : errors) {
        std::cout << "  [" << (err.severity == ValidationError::Severity::kError ? "ERROR" : "WARNING")
                  << "] " << err.message << " at " << err.path << std::endl;
    }

    // 测试读取参考XODR文件
    std::cout << "\n=== Testing XODR Reader ===" << std::endl;
    XodrReader reader;
    auto loaded_map = reader.read("../help/ref_map/dongce_lanechange_basic.xodr");
    if (loaded_map) {
        std::cout << "Loaded map: " << loaded_map->name() << std::endl;
        std::cout << "Number of roads: " << loaded_map->num_roads() << std::endl;
        if (loaded_map->num_roads() > 0) {
            const auto* loaded_road = loaded_map->get_road(0);
            if (loaded_road) {
                std::cout << "First road: " << loaded_road->id() << std::endl;
                std::cout << "Road length: " << loaded_road->length() << std::endl;
                std::cout << "Geometries: " << loaded_road->plan_view().num_geometries() << std::endl;
            }
        }
    } else {
        std::cout << "Failed to load XODR: " << reader.error_message() << std::endl;
    }

    // 测试读取包含 paramPoly3 的文件
    std::cout << "\n=== Testing paramPoly3 Reader ===" << std::endl;
    auto loaded_map2 = reader.read("../help/ref_map/dongce_s_curve.xodr");
    if (loaded_map2) {
        std::cout << "Loaded S-Curve map: " << loaded_map2->num_roads() << " roads" << std::endl;
        for (size_t i = 0; i < loaded_map2->num_roads(); ++i) {
            const auto* road = loaded_map2->get_road(i);
            if (road) {
                std::cout << "Road " << road->id() << ": length=" << road->length() << std::endl;
                const auto& pv = road->plan_view();
                for (size_t j = 0; j < pv.num_geometries(); ++j) {
                    const auto* geom = pv.get_geometry(j);
                    if (geom) {
                        std::cout << "  Geometry " << j << ": type=" << static_cast<int>(geom->type()) << std::endl;
                        if (geom->type() == GeometryType::kPoly3) {
                            const ParamPoly3* poly = dynamic_cast<const ParamPoly3*>(geom);
                            if (poly) {
                                std::cout << "    ParamPoly3: length=" << poly->length() << std::endl;
                                std::cout << "      aU=" << poly->aU() << " bU=" << poly->bU() 
                                          << " cU=" << poly->cU() << " dU=" << poly->dU() << std::endl;
                                std::cout << "      aV=" << poly->aV() << " bV=" << poly->bV() 
                                          << " cV=" << poly->cV() << " dV=" << poly->dV() << std::endl;
                                std::cout << "      pRange=" << (poly->range() == Poly3Range::kNormalized ? "normalized" : "arcLength") << std::endl;
                            }
                        }
                    }
                }
            }
        }
    } else {
        std::cout << "Failed to load S-Curve XODR: " << reader.error_message() << std::endl;
    }

    std::cout << "\n=== Test Complete ===" << std::endl;

    // ============ 测试编辑器模块 ============
    std::cout << "\n=== Testing Editor Module ===" << std::endl;

    // 创建编辑器
    editor::MapEditor map_editor;

    // 创建地图
    auto editor_map = std::make_shared<OpenDriveMap>();
    editor_map->set_name("Editor Test Map");
    editor_map->set_version("1.6");

    // 设置地图
    map_editor.SetMap(editor_map);
    std::cout << "Map set to editor: " << (map_editor.HasMap() ? "yes" : "no") << std::endl;

    // 添加道路（通过编辑器）
    auto new_road2 = std::make_unique<Road>("road_editor_test");
    new_road2->set_name("Editor Test Road");
    new_road2->plan_view().add_geometry(std::make_unique<Line>(0.0, 0.0, 0.0, 0.0, 50.0));

    // 添加车道段和车道
    auto lane_section2 = std::make_unique<LaneSection>(0.0);
    auto center_lane2 = std::make_unique<Lane>(0);
    center_lane2->set_type(LaneType::kDriving);
    lane_section2->add_lane(std::move(center_lane2));
    auto left_lane2 = std::make_unique<Lane>(-1);
    left_lane2->set_type(LaneType::kDriving);
    left_lane2->add_width(std::make_unique<LaneWidth>(0.0, 3.5, 0.0, 0.0, 0.0));
    lane_section2->add_lane(std::move(left_lane2));
    new_road2->add_lane_section(std::move(lane_section2));

    map_editor.AddRoad(std::move(new_road2));
    std::cout << "Road added, roads count: " << editor_map->num_roads() << std::endl;

    // 测试撤销/重做
    std::cout << "Can undo: " << (map_editor.CanUndo() ? "yes" : "no") << std::endl;
    std::cout << "Can redo: " << (map_editor.CanRedo() ? "yes" : "no") << std::endl;

    // 撤销
    map_editor.Undo();
    std::cout << "After undo, roads count: " << editor_map->num_roads() << std::endl;
    std::cout << "Can undo: " << (map_editor.CanUndo() ? "yes" : "no") << std::endl;
    std::cout << "Can redo: " << (map_editor.CanRedo() ? "yes" : "no") << std::endl;

    // 重做
    map_editor.Redo();
    std::cout << "After redo, roads count: " << editor_map->num_roads() << std::endl;

    // 测试选择
    editor::Selection sel;
    sel.type = editor::SelectableType::ROAD;
    sel.road_id = "road_editor_test";
    map_editor.Select(sel);
    std::cout << "Selection: " << (map_editor.HasSelection() ? "yes" : "no") << std::endl;
    if (map_editor.HasSelection()) {
        std::cout << "Selected: " << map_editor.GetSelection()[0].to_string() << std::endl;
    }
    map_editor.ClearSelection();
    std::cout << "After clear, selection: " << (map_editor.HasSelection() ? "yes" : "no") << std::endl;

    // 测试验证引擎
    std::cout << "\n=== Testing ValidationEngine ===" << std::endl;
    editor::ValidationEngine validation_engine;
    auto validation_result = validation_engine.Validate(*editor_map);
    std::cout << "Validation errors: " << validation_result.GetErrorCount() << std::endl;
    std::cout << "Validation warnings: " << validation_result.GetWarningCount() << std::endl;
    std::cout << "Validation infos: " << validation_result.GetInfoCount() << std::endl;

    std::cout << "\n=== Editor Test Complete ===" << std::endl;

    return 0;
}
