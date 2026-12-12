#include "../telemetry/cpu_sample.hpp"
#include <limits>
#include <cmath>
using namespace dioe::resources;
int main() {
    std::istringstream a("cpu 10 0 20 100 5 0 0 0 8 0\ncpu0 0 0 0 0\n");
    std::istringstream b("cpu 20 0 30 170 15 0 0 0 18 0\n");
    auto x=parse_cpu(a),y=parse_cpu(b);
    if(!x || !y) return 1;
    auto u=cpu_utilization(*x,*y);
    if(!u || std::abs(*u-20)>1e-9) return 2;
    if(cpu_utilization(*x,*x) || cpu_utilization(*y,*x)) return 3;
    std::istringstream bad("cpu 1 2 -3 4 5 6 7 8"),short_row("cpu 1 2 3 4"),wrong("cpu0 1 2 3 4 5 6 7 8");
    if(parse_cpu(bad) || parse_cpu(short_row) || parse_cpu(wrong)) return 4;
    CpuSample zero{},large{};
    large.fill(std::numeric_limits<std::uint64_t>::max());
    u=cpu_utilization(zero,large);
    if(!u || std::abs(*u-75)>1e-9) return 5;
    return 0;
}
