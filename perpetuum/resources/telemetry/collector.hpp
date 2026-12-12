#pragma once
#include "reconcile.hpp"
#include <chrono>
#include <charconv>
#include <fstream>
#include <sstream>
#include <limits>
#include <string>
namespace dioe::resources {
using MeasurementClock = std::chrono::steady_clock;
struct CollectedMemory {
    MemorySample sample;
    MeasurementClock::time_point started;
    MeasurementClock::time_point finished;
};
inline std::optional<Amount> parse_host_memory(std::istream& input) {
    std::string line;
    std::optional<Amount> result;
    while(std::getline(input,line)) {
        if(!line.starts_with("MemAvailable:")) continue;
        if(result) return std::nullopt;
        std::istringstream row(line.substr(13));
        std::string number, unit, extra;
        if(!(row>>number>>unit) || unit!="kB" || row>>extra) return std::nullopt;
        Amount value=0;
        auto parsed=std::from_chars(number.data(),number.data()+number.size(),value);
        if(parsed.ec!=std::errc{} || parsed.ptr!=number.data()+number.size() ||
           value>std::numeric_limits<Amount>::max()/1024) return std::nullopt;
        result=value*1024;
    }
    return input.bad()?std::nullopt:result;
}
inline CollectedMemory collect_host_memory() {
    CollectedMemory result{};
    result.started=MeasurementClock::now();
    std::ifstream input("/proc/meminfo");
    if(input) result.sample.host_headroom=parse_host_memory(input);
    result.finished=MeasurementClock::now();
    // Host-only evidence cannot establish cgroup scope or authorize admission.
    result.sample.fresh=result.sample.host_headroom.has_value();
    return result;
}
}
