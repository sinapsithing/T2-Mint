#include "dioe/registry.hpp"
#include <chrono>
using namespace dioe;
using namespace std::chrono_literals;
int main() {
    Registry r;
    auto now = Clock::time_point{};
    Node n{"node-001",4,6144ULL*1024*1024,1000,{"cpp","storage"},1};
    if (!r.publish(n,now) || r.publish(n,now)) return 1;
    if (!r.lookup(n.id,now+1s,5s) || r.lookup(n.id,now+5s,5s)) return 2;
    n.sequence=2;
    if (!r.publish(n,now+2s) || r.available(now+3s,5s).size()!=1) return 3;
    n.id="../invalid";
    if (r.publish(n,now+3s)) return 4;
    return 0;
}
