#pragma once
#include "../../telemetry/collector.hpp"
namespace dioe::resources {
struct ResourceSample {
    std::uint64_t sequence{};
    MeasurementClock::time_point measured{};
    std::optional<Amount> host_headroom;
    std::optional<Amount> cgroup_headroom;
    bool trusted_scope=false;
};
}
