#include "../admission/reservations.hpp"
using namespace dioe::resources;
using namespace std::chrono_literals;
int main() {
    Budget b;
    b.available={1000,1000,1000,1000};
    b.fresh=true;
    Reservations r(b);
    if(r.reserve("a",{0,200,0,0})!=Decision::admit) return 1;
    MemorySample s{1000,800,true,true};
    if(!r.publish_memory(1,s,100,1h)) return 2;
    auto snap=r.snapshot();
    if(snap.available[1]!=700 || snap.reserved[1]!=200) return 3;
    if(r.reserve("cpu",{1,0,0,0})!=Decision::defer) return 4;
    if(r.reserve("large",{0,501,0,0})!=Decision::deny) return 5;
    if(r.reserve("fit",{0,500,0,0})!=Decision::admit) return 6;
    if(r.publish_memory(1,s,0,1h)) return 7;
    s.trusted_scope=false;
    if(!r.publish_memory(2,s,0,1h)) return 8;
    if(r.reserve("unknown",{0,1,0,0})!=Decision::defer) return 9;
    if(!r.release("a") || !r.release("fit")) return 10;
    return 0;
}
