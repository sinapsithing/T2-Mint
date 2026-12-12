#pragma once
#include <charconv>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <optional>
#include <sstream>
#include <string>
namespace dioe::resources {
struct Stall {
    double avg10{},avg60{},avg300{};
    std::uint64_t total_us{};
};
struct PsiSample { std::optional<Stall> some,full; };
inline bool psi_average(const std::string& token,const std::string& prefix,double& out) {
    if(!token.starts_with(prefix)) return false;
    auto first=token.data()+prefix.size(),last=token.data()+token.size();
    auto r=std::from_chars(first,last,out,std::chars_format::fixed);
    return r.ec==std::errc{} && r.ptr==last && std::isfinite(out) && out>=0 && out<=100;
}
inline std::optional<PsiSample> parse_psi(std::istream& input) {
    PsiSample sample;
    std::string line;
    while(std::getline(input,line)) {
        std::istringstream row(line);
        std::string kind,a,b,c,d,extra;
        Stall s;
        if(!(row>>kind>>a>>b>>c>>d) || row>>extra ||
           !psi_average(a,"avg10=",s.avg10) ||
           !psi_average(b,"avg60=",s.avg60) ||
           !psi_average(c,"avg300=",s.avg300) || !d.starts_with("total="))
            return std::nullopt;
        auto r=std::from_chars(d.data()+6,d.data()+d.size(),s.total_us);
        if(r.ec!=std::errc{} || r.ptr!=d.data()+d.size()) return std::nullopt;
        if(kind=="some" && !sample.some) sample.some=s;
        else if(kind=="full" && !sample.full) sample.full=s;
        else return std::nullopt;
    }
    if(input.bad() || !sample.some) return std::nullopt;
    return sample;
}
struct HostPressure {
    std::optional<PsiSample> cpu,memory,io;
};
inline HostPressure collect_host_pressure() {
    std::ifstream cpu("/proc/pressure/cpu"),mem("/proc/pressure/memory"),io("/proc/pressure/io");
    return {parse_psi(cpu),parse_psi(mem),parse_psi(io)};
}
}
