#pragma once
#include "../../../resources/telemetry/collector.hpp"
#include "../../../resources/prediction/pressure/psi_parser.hpp"
#include "../../../resources/telemetry/hardware.hpp"
#include <ostream>
#include <locale>
#include <iomanip>
namespace dioe::desktop {
struct Observatory {
    std::optional<resources::Amount> host_memory_available;
    resources::HostPressure pressure;
    std::optional<resources::Amount> affinity_cpus,filesystem_available_bytes;
};
inline Observatory collect_observatory() {
    return {resources::collect_host_memory().sample.host_headroom,
            resources::collect_host_pressure(),resources::affinity_cpu_count(),
            resources::filesystem_available(".")};
}
inline void write_observatory(std::ostream& out,const Observatory& sample) {
    std::ostringstream json;
    json.imbue(std::locale::classic());
    json << "{\"schema\":1,\"host_memory_available_bytes\":";
    if(sample.host_memory_available) json << *sample.host_memory_available;
    else json << "null";
    const auto metric=[&](const char* name,const std::optional<resources::PsiSample>& p) {
        json << ",\"" << name << "\":";
        if(p && p->some && std::isfinite(p->some->avg10) &&
           p->some->avg10>=0 && p->some->avg10<=100)
            json << std::setprecision(10) << p->some->avg10;
        else json << "null";
    };
    metric("cpu_psi_some_avg10",sample.pressure.cpu);
    metric("memory_psi_some_avg10",sample.pressure.memory);
    metric("io_psi_some_avg10",sample.pressure.io);
    const auto amount=[&](const char* name,std::optional<resources::Amount> value) {
        json << ",\"" << name << "\":";
        if(value) json << *value; else json << "null";
    };
    amount("affinity_cpus",sample.affinity_cpus);
    amount("filesystem_available_bytes",sample.filesystem_available_bytes);
    json << ",\"allocation_authorized\":false}\n";
    out << json.str();
}
}
