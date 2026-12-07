#include "../distributed/publication.hpp"
using namespace dioe::resources;
using namespace std::chrono_literals;
int main() {
    using P=ResourcePublications;
    P registry(1,10s);
    P::Time t{};
    NodeResourceDescriptor d{"node",1,{100,std::nullopt,0,500}};
    if(!registry.publish(d,t)) return 1;
    auto found=registry.lookup("node",t+9s);
    if(!found || found->available[1] || found->available[2]!=0) return 2;
    if(registry.lookup("node",t+10s) || registry.lookup("node",t-1s)) return 3;
    if(registry.publish(d,t+11s)) return 4;
    d.sequence=2;
    if(registry.publish(d,t-1s) || !registry.publish(d,t+11s)) return 5;
    if(!registry.lookup("node",t+20s) || registry.lookup("node",t+21s)) return 6;
    if(registry.publish({"other",1,{}},t+30s)) return 7;
    if(registry.publish({"",1,{}},t)) return 8;
    P invalid(1,0s);
    if(invalid.publish(d,t)) return 9;
    return 0;
}
