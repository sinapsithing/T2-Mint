#include "../telemetry/reconcile.hpp"
#include <limits>
using namespace dioe::resources;
int main() {
    MemorySample s{1000,800,true,true};
    if(new_memory_budget(s,200,100)!=500) return 1;
    if(new_memory_budget(s,900,100)!=0) return 2;
    if(new_memory_budget(s,0,std::numeric_limits<Amount>::max())!=0) return 3;
    s.trusted_scope=false;
    if(new_memory_budget(s,0,0)) return 4;
    s.trusted_scope=true;
    s.fresh=false;
    if(new_memory_budget(s,0,0)) return 5;
    s.fresh=true;
    s.cgroup_headroom.reset();
    if(new_memory_budget(s,0,0)) return 6;
    s.cgroup_headroom=0;
    if(new_memory_budget(s,0,0)!=0) return 7;
    return 0;
}
