#include "map_base/junction.h"

namespace map_base {

void Junction::add_connection(std::unique_ptr<JunctionConnection> connection) {
    if (connection) {
        connections_.push_back(std::move(connection));
    }
}

const JunctionConnection* Junction::get_connection(size_t index) const {
    if (index < connections_.size()) {
        return connections_[index].get();
    }
    return nullptr;
}

std::unique_ptr<Junction> Junction::clone() const {
    auto junction = std::make_unique<Junction>(id_);
    junction->set_name(name_);
    // 克隆连接道
    for (size_t i = 0; i < connections_.size(); ++i) {
        const auto* conn = connections_[i].get();
        if (conn) {
            auto new_conn = std::make_unique<JunctionConnection>(
                conn->id(), conn->incoming_road(),
                conn->connecting_road(), conn->contact_point());
            junction->add_connection(std::move(new_conn));
        }
    }
    return junction;
}

}  // namespace map_base

