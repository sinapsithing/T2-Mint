#include "../prediction/mathematics/history_stats.hpp"
using namespace dioe::resources;
int main() {
    Ewma e(0.5);
    if(e.snapshot() || !e.push(10) || !e.push(20)) return 1;
    auto s=e.snapshot();
    if(s->mean!=15 || s->variance!=25 || s->count!=2) return 2;
    if(e.push(-1) || e.push(std::numeric_limits<double>::infinity()) ||
       e.snapshot()->count!=2) return 3;
    Ewma invalid(0), direct(1);
    if(invalid.push(1) || !direct.push(1) || !direct.push(5) ||
       direct.snapshot()->mean!=5 || direct.snapshot()->variance!=0) return 4;
    ResourceHistory<3> h;
    auto now=MeasurementClock::now();
    h.push({1,now,10,std::nullopt,false});
    h.push({2,now,20,0,false});
    h.push({3,now,std::nullopt,10,false});
    auto stats=summarize(h,0.5);
    if(!stats.host || !stats.cgroup || stats.host->mean!=15 ||
       stats.cgroup->mean!=5 || stats.cgroup->count!=2) return 5;
    return 0;
}
