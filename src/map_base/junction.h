#pragma once

#include <string>
#include <vector>
#include <memory>

namespace map_base {

/**
 * @brief 交叉口连接道
 */
class JunctionConnection {
public:
    JunctionConnection() = default;
    JunctionConnection(const std::string& id, const std::string& incoming_road,
                      const std::string& connecting_road, const std::string& contact_point)
        : id_(id), incoming_road_(incoming_road),
          connecting_road_(connecting_road), contact_point_(contact_point) {}

    const std::string& id() const { return id_; }
    const std::string& incoming_road() const { return incoming_road_; }
    const std::string& connecting_road() const { return connecting_road_; }
    const std::string& contact_point() const { return contact_point_; }

    void set_id(const std::string& id) { id_ = id; }
    void set_incoming_road(const std::string& road) { incoming_road_ = road; }
    void set_connecting_road(const std::string& road) { connecting_road_ = road; }
    void set_contact_point(const std::string& point) { contact_point_ = point; }

private:
    std::string id_;
    std::string incoming_road_;
    std::string connecting_road_;
    std::string contact_point_;  // "start" 或 "end"
};

/**
 * @brief 交叉口
 *
 * 表示道路交叉口，包含连接道信息
 */
class Junction {
public:
    Junction() = default;
    explicit Junction(const std::string& id) : id_(id) {}

    const std::string& id() const { return id_; }
    const std::string& name() const { return name_; }

    void set_id(const std::string& id) { id_ = id; }
    void set_name(const std::string& name) { name_ = name; }

    /**
     * @brief 添加连接道
     * @param connection 连接道
     */
    void add_connection(std::unique_ptr<JunctionConnection> connection);

    /**
     * @brief 获取连接道数量
     * @return 连接道数量
     */
    size_t num_connections() const { return connections_.size(); }

    /**
     * @brief 获取连接道
     * @param index 连接道索引
     * @return 连接道指针
     */
    const JunctionConnection* get_connection(size_t index) const;

    /**
     * @brief 克隆
     * @return 克隆的交叉口
     */
    std::unique_ptr<Junction> clone() const;

private:
    std::string id_;
    std::string name_;
    std::vector<std::unique_ptr<JunctionConnection>> connections_;
};

}  // namespace map_base

