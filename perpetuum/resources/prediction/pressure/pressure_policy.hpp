#pragma once
#include "psi_parser.hpp"
namespace dioe::resources {
enum class Pressure { unknown,normal,elevated,critical };
// Advisory classification of one metric, not a global admission decision.
inline Pressure classify_pressure(std::optional<double> avg10,
                                  double elevated=10,double critical=30) noexcept {
    if(!avg10 || !std::isfinite(*avg10) || *avg10<0 || *avg10>100 ||
       !std::isfinite(elevated) || !std::isfinite(critical) ||
       elevated<=0 || critical<=elevated || critical>100) return Pressure::unknown;
    if(*avg10>=critical) return Pressure::critical;
    if(*avg10>=elevated) return Pressure::elevated;
    return Pressure::normal;
}
}
