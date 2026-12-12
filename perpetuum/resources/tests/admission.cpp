#include "../admission/policy.hpp"
#include <limits>
using namespace dioe::resources;
int main() {
    Budget b;
    Request r{1000,1024,0,0};
    if(evaluate(r,b)!=Decision::defer) return 1;
    b.fresh=true;
    b.available={2000,2048,std::nullopt,std::nullopt};
    b.reserved={1000,1024,0,0};
    if(evaluate(r,b)!=Decision::admit) return 2;
    r[2]=1;
    if(evaluate(r,b)!=Decision::defer) return 3;
    r[0]=1001;
    if(evaluate(r,b)!=Decision::deny) return 4;
    b.reserved[0]=std::numeric_limits<Amount>::max();
    if(evaluate(r,b)!=Decision::deny) return 5;
    if(evaluate({},b)!=Decision::deny) return 6;
    b.fresh=false;
    if(evaluate(r,b)!=Decision::defer) return 7;
    return 0;
}
