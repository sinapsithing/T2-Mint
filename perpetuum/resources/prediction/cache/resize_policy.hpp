#pragma once
#include "../../admission/policy.hpp"
#include "../pressure/pressure_policy.hpp"
#include <algorithm>
namespace dioe::resources {
enum class ResizeAction { hold,grow,shrink };
struct CachePolicy {
    Amount minimum,maximum,step,low_headroom,high_headroom;
};
struct CacheInput {
    Amount current;
    std::optional<Amount> headroom;
    Pressure pressure=Pressure::unknown;
    bool fresh=false,trusted=false;
};
struct ResizeDecision { ResizeAction action; Amount target; };
inline ResizeDecision recommend_resize(const CachePolicy& p,const CacheInput& s) noexcept {
    const ResizeDecision hold{ResizeAction::hold,s.current};
    if(p.minimum>p.maximum || !p.step || p.low_headroom>=p.high_headroom ||
       s.current<p.minimum || s.current>p.maximum || !s.fresh ||
       !s.headroom || s.pressure==Pressure::unknown) return hold;
    if(s.pressure==Pressure::critical || *s.headroom<=p.low_headroom) {
        auto reduction=std::min(p.step,s.current-p.minimum);
        return reduction?ResizeDecision{ResizeAction::shrink,s.current-reduction}:hold;
    }
    if(!s.trusted || s.pressure!=Pressure::normal || *s.headroom<p.high_headroom)
        return hold;
    auto increase=std::min({p.step,p.maximum-s.current,*s.headroom-p.high_headroom});
    return increase?ResizeDecision{ResizeAction::grow,s.current+increase}:hold;
}
}
