#include "../distributed/descriptor.hpp"
using namespace dioe::resources;
int main() {
    dioe::Node node{"edge",8,16000,9000,{},42};
    Budget budget{{2000,8000,std::nullopt,5000},{500,2000,0,5000},true};
    auto d=describe_node(node,budget);
    if(!d || d->id!="edge" || d->sequence!=42) return 1;
    if(d->available[0]!=1500 || d->available[1]!=6000 ||
       d->available[2] || d->available[3]!=0) return 2;
    budget.fresh=false;
    if(describe_node(node,budget)) return 3;
    budget.fresh=true;budget.reserved[0]=2001;
    if(describe_node(node,budget)) return 4;
    budget.reserved[0]=0;node.id.clear();
    if(describe_node(node,budget)) return 5;
    return 0;
}
