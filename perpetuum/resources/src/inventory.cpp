#include <filesystem>
#include <fstream>
#include <iostream>
#include <optional>
#include <string>
#include <cstdint>
#include <limits>
#include <sched.h>
#include <charconv>

using U = std::uint64_t;
std::optional<U> number(const std::string& s) {
    U n{};
    auto [p,e] = std::from_chars(s.data(),s.data()+s.size(),n);
    if(e != std::errc{} || p != s.data()+s.size()) return {};
    return n;
}
std::optional<U> available_memory() {
    std::ifstream f("/proc/meminfo");
    std::string line;
    while(std::getline(f,line)) {
        if(line.rfind("MemAvailable:",0)!=0) continue;
        auto start=line.find_first_not_of(" \t",13);
        if(start==std::string::npos) return {};
        auto end=line.find_first_of(" \t",start);
        if(end==std::string::npos) return {};
        auto unit=line.find_first_not_of(" \t",end);
        if(unit==std::string::npos || line.substr(unit)!="kB") return {};
        auto n=number(line.substr(start,end-start));
        if(n && *n<=std::numeric_limits<U>::max()/1024) return *n*1024;
        return {};
    }
    return {};
}
void emit(std::optional<U> n) {
    if(n) std::cout << *n; else std::cout << "null";
}
int main(int argc,char** argv) {
    if(argc>2) return 2;
    std::error_code ec;
    auto space=std::filesystem::space(argc==2?argv[1]:".",ec);
    if(ec || space.available==std::uintmax_t(-1)) return 3;
    cpu_set_t cpus;
    CPU_ZERO(&cpus);
    std::optional<U> cpu;
    if(sched_getaffinity(0,sizeof cpus,&cpus)==0) cpu=CPU_COUNT(&cpus);
    std::cout << "{\"schema\":1,\"affinity_cpus\":";
    emit(cpu);
    std::cout << ",\"host_memory_available_bytes\":";
    emit(available_memory());
    std::cout << ",\"filesystem_available_bytes\":" << space.available
              << ",\"cgroup_effective_limits\":null,\"allocation_authorized\":false}\n";
}
