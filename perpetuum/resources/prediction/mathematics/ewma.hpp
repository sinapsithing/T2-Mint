#pragma once
#include <cmath>
#include <optional>
#include <cstdint>
#include <limits>
namespace dioe::resources {
struct ExponentialStats {
    double mean{};
    double variance{};
    std::uint64_t count{};
};
class Ewma {
    double alpha_;
    ExponentialStats state_{};
public:
    explicit Ewma(double alpha=0.1) noexcept:alpha_(alpha) {}
    bool push(double value) noexcept {
        if(!std::isfinite(alpha_) || alpha_<=0 || alpha_>1 ||
           !std::isfinite(value) || value<0 ||
           state_.count==std::numeric_limits<std::uint64_t>::max()) return false;
        if(!state_.count) {state_={value,0,1};return true;}
        if(alpha_==1) {state_={value,0,state_.count+1};return true;}
        const double delta=value-state_.mean;
        const double mean=state_.mean+alpha_*delta;
        const double variance=(1-alpha_)*(state_.variance+alpha_*delta*delta);
        if(!std::isfinite(mean) || !std::isfinite(variance)) return false;
        state_={mean,variance,state_.count+1};
        return true;
    }
    std::optional<ExponentialStats> snapshot() const noexcept {
        if(!state_.count) return std::nullopt;
        return state_;
    }
};
}
