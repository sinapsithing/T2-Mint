#include "../distributed/publication.hpp"
using namespace dioe::resources;
using namespace std::chrono_literals;
int main() {
    ResourcePublications r(4,10s);
    ResourcePublications::Time t{};
    if(!r.publish({"z",1,{1000,8000,4000,10000}},t) ||
       !r.publish({"a",1,{1000,8000,std::nullopt,10000}},t) ||
       !r.publish({"b",1,{1000,7999,4000,10000}},t) ||
       !r.publish({"old",1,{1000,8000,4000,10000}},t-5s)) return 1;
    auto m=r.match({1000,8000,0,0},t+5s);
    if(m.size()!=2 || m[0].id!="a" || m[1].id!="z") return 2;
    m=r.match({1000,8000,4000,10000},t+5s);
    if(m.size()!=1 || m[0].id!="z") return 3;
    if(!r.match({0,0,0,0},t).empty() ||
       !r.match({1,1,0,0},t+10s).empty() ||
       !r.match({1,1,0,0},t-6s).empty()) return 4;
    if(!r.publish({"z",2,{1000,0,4000,10000}},t+6s)) return 5;
    if(!r.match({1000,8000,4000,0},t+6s).empty()) return 6;
    return 0;
}
