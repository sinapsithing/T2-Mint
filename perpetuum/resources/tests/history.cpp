#include "../prediction/history/ring_buffer.hpp"
using namespace dioe::resources;
using namespace std::chrono_literals;
int main() {
    ResourceHistory<3> h;
    auto now=MeasurementClock::now();
    if(h.size()!=0 || h.at(0) || h.push({0,now,1,2,false})) return 1;
    for(std::uint64_t i=1;i<=5;++i)
        if(!h.push({i,now+std::chrono::milliseconds(i),i,std::nullopt,false})) return 2;
    if(h.size()!=3 || h.capacity()!=3 || h.at(3)) return 3;
    for(std::size_t i=0;i<3;++i) {
        auto s=h.at(i);
        if(!s || s->sequence!=i+3 || s->host_headroom!=i+3 ||
           s->cgroup_headroom || s->trusted_scope) return 4;
    }
    if(h.push({5,now+6ms,1,2,true}) || h.push({6,now,1,2,true})) return 5;
    if(h.at(2)->sequence!=5) return 6;
    ResourceHistory<1> single;
    if(!single.push({1,now,0,0,false}) || !single.push({2,now,0,0,false}) ||
       single.size()!=1 || single.at(0)->sequence!=2) return 7;
    return 0;
}
