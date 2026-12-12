#pragma once
#include "collector.hpp"
#include <filesystem>
namespace dioe::resources {
namespace fs = std::filesystem;
inline std::optional<Amount> decimal_metric(const std::string& value) {
    Amount n{};
    auto r=std::from_chars(value.data(),value.data()+value.size(),n);
    if(r.ec!=std::errc{} || r.ptr!=value.data()+value.size()) return std::nullopt;
    return n;
}
inline std::optional<std::string> metric_token(const fs::path& path) {
    std::ifstream in(path);
    std::string value, extra;
    if(!(in>>value) || in>>extra || in.bad()) return std::nullopt;
    return value;
}
// Explicit trusted filesystem paths only; visible limits are not proof of scope.
inline std::optional<Amount> visible_memory_headroom(const fs::path& root,
                                                     const fs::path& group) {
    std::error_code ec;
    auto base=fs::canonical(root,ec);
    if(ec) return std::nullopt;
    auto current=fs::canonical(group,ec);
    if(ec) return std::nullopt;
    auto relative=current.lexically_relative(base);
    if(relative.empty() || *relative.begin()=="..") return std::nullopt;
    std::optional<Amount> result;
    for(;;) {
        auto limit=metric_token(current/"memory.max");
        if(!limit) return std::nullopt;
        if(*limit!="max") {
            auto cap=decimal_metric(*limit);
            auto usage=metric_token(current/"memory.current");
            if(!cap || !usage) return std::nullopt;
            auto used=decimal_metric(*usage);
            if(!used) return std::nullopt;
            auto free=*cap-std::min(*cap,*used);
            result=result?std::min(*result,free):free;
        }
        if(current==base) break;
        current=current.parent_path();
    }
    return result;
}
inline CollectedMemory collect_visible_memory(const fs::path& root,const fs::path& group) {
    auto result=collect_host_memory();
    result.sample.cgroup_headroom=visible_memory_headroom(root,group);
    result.finished=MeasurementClock::now();
    result.sample.fresh=result.sample.host_headroom.has_value() &&
                        result.sample.cgroup_headroom.has_value();
    return result;
}
}
