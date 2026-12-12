#include "../distributed/integration.hpp"
using namespace dioe::resources;
using namespace std::chrono_literals;
int main() {
    dioe::Registry nodes;
    ResourcePublications resources(4,20s);
    ResourcePublications::Time t{};
    if(!nodes.publish({"node",4,8192,10000,{},1},t) ||
       !resources.publish({"node",1,{1000,8000,0,5000}},t) ||
       !resources.publish({"unknown",1,{1000,8000,0,5000}},t)) return 1;
    Request request{1000,8000,0,0};
    auto m=live_matches(resources,nodes,request,t+1s,10s);
    if(m.size()!=1 || m[0].id!="node") return 2;
    if(!live_matches(resources,nodes,request,t+10s,10s).empty() ||
       !live_matches(resources,nodes,request,t,0s).empty()) return 3;
    if(!nodes.publish({"node",4,8192,10000,{},2},t+2s)) return 4;
    if(!live_matches(resources,nodes,request,t+2s,10s).empty()) return 5;
    if(!resources.publish({"node",2,{1000,8000,0,5000}},t+2s)) return 6;
    if(live_matches(resources,nodes,request,t+3s,10s).size()!=1) return 7;
    return 0;
}
