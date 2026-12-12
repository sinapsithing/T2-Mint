#include "../prediction/cache/resize_policy.hpp"
#include <limits>
using namespace dioe::resources;
int main() {
    CachePolicy p{100,1000,100,200,500};
    CacheInput s{500,800,Pressure::normal,true,true};
    auto d=recommend_resize(p,s);
    if(d.action!=ResizeAction::grow || d.target!=600) return 1;
    s.headroom=550;
    if(recommend_resize(p,s).target!=550) return 2;
    s.headroom=400;
    if(recommend_resize(p,s).action!=ResizeAction::hold) return 3;
    s.pressure=Pressure::critical;
    if(recommend_resize(p,s).target!=400) return 4;
    s.current=150;
    if(recommend_resize(p,s).target!=100) return 5;
    s.fresh=false;
    if(recommend_resize(p,s).target!=150) return 6;
    s={500,800,Pressure::normal,true,false};
    if(recommend_resize(p,s).action!=ResizeAction::hold) return 7;
    s.trusted=true;s.headroom.reset();
    if(recommend_resize(p,s).action!=ResizeAction::hold) return 8;
    s={950,800,Pressure::normal,true,true};
    if(recommend_resize(p,s).target!=1000) return 9;
    auto max=std::numeric_limits<Amount>::max();
    if(recommend_resize({0,max,max,1,2},{max-1,max,Pressure::normal,true,true}).target!=max) return 10;
    if(recommend_resize({1000,100,100,200,500},s).action!=ResizeAction::hold) return 11;
    return 0;
}
