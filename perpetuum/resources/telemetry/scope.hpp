#pragma once
#include "cgroup_collector.hpp"
namespace dioe::resources {
inline std::optional<fs::path> discover_visible_group(std::istream& membership,
                                                      std::istream& mounts) {
    std::string line;
    std::optional<fs::path> relative;
    while(std::getline(membership,line)) {
        if(!line.starts_with("0::")) continue;
        if(relative) return std::nullopt;
        auto raw=line.substr(3);
        if(raw.empty() || raw.front()!='/' || raw.find('\\')!=std::string::npos ||
           raw.find('\0')!=std::string::npos) return std::nullopt;
        fs::path path(raw);
        for(const auto& part:path)
            if(part==".." || part==".") return std::nullopt;
        relative=path.relative_path();
    }
    if(!relative || membership.bad()) return std::nullopt;
    unsigned count=0;
    while(std::getline(mounts,line)) {
        auto sep=line.find(" - ");
        if(sep==std::string::npos) return std::nullopt;
        std::istringstream tail(line.substr(sep+3));
        std::string type;
        if(!(tail>>type)) return std::nullopt;
        if(type!="cgroup2") continue;
        std::istringstream fields(line.substr(0,sep));
        std::string id,parent,device,root,mount;
        if(!(fields>>id>>parent>>device>>root>>mount) ||
           root!="/" || mount!="/sys/fs/cgroup" || ++count!=1)
            return std::nullopt;
    }
    if(count!=1 || mounts.bad()) return std::nullopt;
    return fs::path("/sys/fs/cgroup") / *relative;
}
inline CollectedMemory collect_process_memory() {
    auto started=MeasurementClock::now();
    std::ifstream membership("/proc/self/cgroup"), mounts("/proc/self/mountinfo");
    auto group=discover_visible_group(membership,mounts);
    auto result=group?collect_visible_memory("/sys/fs/cgroup",*group):collect_host_memory();
    result.started=started;
    // A visible root does not establish absence of hidden namespace ancestors.
    result.sample.trusted_scope=false;
    return result;
}
}
