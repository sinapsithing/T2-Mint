#include "../telemetry/collector.hpp"
using namespace dioe::resources;
int main() {
    std::istringstream good("MemTotal: 10000 kB\nMemAvailable: 123 kB\n");
    if(parse_host_memory(good)!=125952) return 1;
    for(const char* bad: {"MemAvailable: -1 kB", "MemAvailable: 1 MB",
                         "MemAvailable: 18446744073709551615 kB",
                         "MemAvailable: 0 kB\nMemAvailable: 1 kB",
                         "MemAvailable: 1 kB extra", "MemTotal: 1 kB"}) {
        std::istringstream input(bad);
        if(parse_host_memory(input)) return 2;
    }
    auto live=collect_host_memory();
    if(live.finished<live.started || live.sample.trusted_scope ||
       live.sample.cgroup_headroom || new_memory_budget(live.sample,0,0)) return 3;
    if(!live.sample.host_headroom) return 4;
    return 0;
}
