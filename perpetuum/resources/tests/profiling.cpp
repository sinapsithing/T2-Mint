#include "../prediction/profiling/workload.hpp"
using namespace dioe::resources;
int main() {
    WorkloadProfiles profiles;
    auto empty=profiles.profile(Workload::compiler);
    if(!empty || empty->usage[0] || empty->peak[1]) return 1;
    if(!profiles.observe({Workload::compiler,{1000,2000,std::nullopt,0}}) ||
       !profiles.observe({Workload::compiler,{2000,1000,std::nullopt,0}}) ||
       !profiles.observe({Workload::inference,{500,8000,4000,std::nullopt}})) return 2;
    auto c=profiles.profile(Workload::compiler);
    auto a=profiles.profile(Workload::inference);
    if(!c || !a || c->usage[0]->count!=2 || c->usage[0]->mean!=1100 ||
       c->peak[1]!=2000 || c->usage[2] || c->peak[3]!=0 ||
       a->usage[1]->mean!=8000 || a->peak[2]!=4000) return 3;
    if(profiles.observe({Workload::compiler,{}}) ||
       profiles.observe({Workload::count,{1,2,3,4}}) ||
       profiles.profile(Workload::count)) return 4;
    if(profiles.profile(Workload::compiler)->usage[0]->count!=2) return 5;
    return 0;
}
