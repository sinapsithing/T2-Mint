#pragma once
#include <chrono>
#include <cstdint>
#include <map>
#include <mutex>
#include <optional>
#include <string>
#include <vector>
namespace dioe {
using Clock = std::chrono::steady_clock;
struct Node {
    std::string id;
    std::uint32_t cpu;
    std::uint64_t memory_bytes;
    std::uint64_t free_storage_bytes;
    std::vector<std::string> capabilities;
    std::uint64_t sequence;
};
class Registry {
    struct Entry { Node node; Clock::time_point seen; };
    mutable std::mutex mutex_;
    std::map<std::string, Entry> nodes_;
public:
    bool publish(Node node, Clock::time_point now);
    std::optional<Node> lookup(const std::string& id, Clock::time_point now,
                               Clock::duration ttl) const;
    std::vector<Node> available(Clock::time_point now, Clock::duration ttl) const;
};
}
