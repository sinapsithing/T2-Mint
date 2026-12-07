#pragma once
#include "ewma.hpp"
#include "../history/ring_buffer.hpp"
namespace dioe::resources {
struct HistoryStats {
    std::optional<ExponentialStats> host;
    std::optional<ExponentialStats> cgroup;
};
template<std::size_t N>
HistoryStats summarize(const ResourceHistory<N>& history,double alpha=0.1) noexcept {
    Ewma host(alpha),cgroup(alpha);
    for(std::size_t i=0;i<history.size();++i) {
        auto s=history.at(i);
        if(s->host_headroom) host.push(static_cast<double>(*s->host_headroom));
        if(s->cgroup_headroom) cgroup.push(static_cast<double>(*s->cgroup_headroom));
    }
    return {host.snapshot(),cgroup.snapshot()};
}
}
