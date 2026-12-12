#include "dioe/registry.hpp"
#include <algorithm>
#include <utility>
namespace dioe {
namespace {
bool valid_id(const std::string& s) {
    return !s.empty() && s.size() <= 64 && std::all_of(s.begin(), s.end(), [](unsigned char c) {
        return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-';
    });
}
bool fresh(Clock::time_point seen, Clock::time_point now, Clock::duration ttl) {
    return ttl > Clock::duration::zero() && now >= seen && now - seen < ttl;
}
}
bool Registry::publish(Node node, Clock::time_point now) {
    if (!valid_id(node.id) || !node.cpu || !node.memory_bytes || !node.sequence ||
        node.capabilities.size() > 32 ||
        !std::all_of(node.capabilities.begin(), node.capabilities.end(), valid_id)) return false;
    std::scoped_lock lock(mutex_);
    auto it = nodes_.find(node.id);
    if (it != nodes_.end() && (node.sequence <= it->second.node.sequence || now < it->second.seen)) return false;
    if (it == nodes_.end() && nodes_.size() >= 1024) return false;
    auto id = node.id;
    nodes_.insert_or_assign(id, Entry{std::move(node), now});
    return true;
}
std::optional<Node> Registry::lookup(const std::string& id, Clock::time_point now, Clock::duration ttl) const {
    std::scoped_lock lock(mutex_);
    auto it = nodes_.find(id);
    if (it == nodes_.end() || !fresh(it->second.seen, now, ttl)) return std::nullopt;
    return it->second.node;
}
std::vector<Node> Registry::available(Clock::time_point now, Clock::duration ttl) const {
    std::scoped_lock lock(mutex_);
    std::vector<Node> out;
    for (const auto& [id, entry] : nodes_)
        if (fresh(entry.seen, now, ttl)) out.push_back(entry.node);
    return out;
}
}
