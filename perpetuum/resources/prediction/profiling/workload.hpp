#pragma once
#include "../mathematics/ewma.hpp"
#include "../../admission/policy.hpp"
#include <array>
namespace dioe::resources {
enum class Workload : std::size_t { compiler,inference,database,agent,service,count };
struct WorkloadObservation {
    Workload kind;
    std::array<std::optional<Amount>,4> usage;
};
struct WorkloadProfile {
    std::array<std::optional<ExponentialStats>,4> usage;
    std::array<std::optional<Amount>,4> peak;
};
class WorkloadProfiles {
    struct Entry {
        std::array<Ewma,4> stats{};
        std::array<std::optional<Amount>,4> peak{};
    };
    std::array<Entry,static_cast<std::size_t>(Workload::count)> entries_{};
public:
    bool observe(const WorkloadObservation& observation) noexcept {
        auto i=static_cast<std::size_t>(observation.kind);
        if(i>=entries_.size()) return false;
        auto next=entries_[i];
        bool any=false;
        for(std::size_t d=0;d<4;++d) {
            if(!observation.usage[d]) continue;
            any=true;
            auto value=*observation.usage[d];
            if(!next.stats[d].push(static_cast<double>(value))) return false;
            if(!next.peak[d] || value>*next.peak[d]) next.peak[d]=value;
        }
        if(!any) return false;
        entries_[i]=next;
        return true;
    }
    std::optional<WorkloadProfile> profile(Workload kind) const noexcept {
        auto i=static_cast<std::size_t>(kind);
        if(i>=entries_.size()) return std::nullopt;
        WorkloadProfile result{};
        for(std::size_t d=0;d<4;++d) {
            result.usage[d]=entries_[i].stats[d].snapshot();
            result.peak[d]=entries_[i].peak[d];
        }
        return result;
    }
};
}
