#pragma once
#include <array>
#include <charconv>
#include <cstdint>
#include <fstream>
#include <optional>
#include <sstream>
#include <string>
namespace dioe::resources {
using CpuSample=std::array<std::uint64_t,8>;
inline std::optional<CpuSample> parse_cpu(std::istream& input) {
    std::string line,label,token;
    if(!std::getline(input,line)) return std::nullopt;
    std::istringstream row(line);
    if(!(row>>label) || label!="cpu") return std::nullopt;
    CpuSample result{};
    for(auto& n:result) {
        if(!(row>>token)) return std::nullopt;
        auto r=std::from_chars(token.data(),token.data()+token.size(),n);
        if(r.ec!=std::errc{} || r.ptr!=token.data()+token.size()) return std::nullopt;
    }
    // Guest counters are already included in user/nice; do not sum them.
    return result;
}
inline std::optional<CpuSample> collect_cpu() {
    std::ifstream input("/proc/stat");
    return parse_cpu(input);
}
inline std::optional<double> cpu_utilization(const CpuSample& before,const CpuSample& after) noexcept {
    long double total=0,busy=0;
    for(std::size_t i=0;i<before.size();++i) {
        if(after[i]<before[i]) return std::nullopt;
        const auto delta=after[i]-before[i];
        total+=static_cast<long double>(delta);
        if(i!=3 && i!=4) busy+=static_cast<long double>(delta);
    }
    if(total==0) return std::nullopt;
    return static_cast<double>(100*busy/total);
}
}
