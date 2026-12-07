#pragma once
#include "../admission/policy.hpp"
#include <algorithm>
namespace dioe::resources {
struct MemorySample {
    std::optional<Amount> host_headroom;
    std::optional<Amount> cgroup_headroom;
    bool trusted_scope = false;
    bool fresh = false;
};
// Conservative: assume every outstanding reservation may still consume memory.
constexpr std::optional<Amount> new_memory_budget(const MemorySample& s,
                                                  Amount reserved,
                                                  Amount safety_margin) noexcept {
    if (!s.trusted_scope || !s.fresh || !s.host_headroom || !s.cgroup_headroom)
        return std::nullopt;
    auto free = std::min(*s.host_headroom, *s.cgroup_headroom);
    free -= std::min(free, safety_margin);
    return free - std::min(free, reserved);
}
}
