#pragma once
#include "../profiling/workload.hpp"
#include <cmath>
#include <limits>
namespace dioe::resources {
struct Prediction {
    std::array<std::optional<Amount>,4> estimated_usage{};
};
class Predictor {
public:
    virtual ~Predictor()=default;
    virtual Prediction predict(const WorkloadProfile& profile) const noexcept=0;
};
class PeakBaseline final:public Predictor {
public:
    Prediction predict(const WorkloadProfile& profile) const noexcept override {
        return {profile.peak};
    }
};
// Reject estimates outside caller-supplied ceilings. Never authorize allocation.
inline std::optional<Prediction> validate_prediction(const Prediction& p,
                                                     const Request& ceilings) noexcept {
    bool any=false;
    for(std::size_t i=0;i<4;++i) {
        if(!p.estimated_usage[i]) continue;
        any=true;
        if(*p.estimated_usage[i]>ceilings[i]) return std::nullopt;
    }
    return any?std::optional<Prediction>{p}:std::nullopt;
}
}
