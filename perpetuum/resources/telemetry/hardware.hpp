#pragma once
#include "../admission/policy.hpp"
#include <filesystem>
#include <limits>
#include <sched.h>
namespace dioe::resources {
inline std::optional<Amount> affinity_cpu_count() noexcept {
    cpu_set_t cpus;
    CPU_ZERO(&cpus);
    if(sched_getaffinity(0,sizeof cpus,&cpus)!=0) return std::nullopt;
    const auto count=CPU_COUNT(&cpus);
    if(count<=0) return std::nullopt;
    return static_cast<Amount>(count);
}
inline std::optional<Amount> filesystem_available(const std::filesystem::path& path) {
    std::error_code ec;
    const auto space=std::filesystem::space(path,ec);
    if(ec || space.available==std::uintmax_t(-1) ||
       space.available>std::numeric_limits<Amount>::max()) return std::nullopt;
    return static_cast<Amount>(space.available);
}
}
