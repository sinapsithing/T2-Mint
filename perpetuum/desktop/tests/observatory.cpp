#include "dioe/observatory.hpp"
#include <limits>
using namespace dioe::desktop;
int main() {
    Observatory s{};
    std::ostringstream out;
    write_observatory(out,s);
    if(out.str()!="{\"schema\":1,\"host_memory_available_bytes\":null,\"cpu_psi_some_avg10\":null,\"memory_psi_some_avg10\":null,\"io_psi_some_avg10\":null,\"affinity_cpus\":null,\"filesystem_available_bytes\":null,\"host_cpu_utilization_percent\":null,\"allocation_authorized\":false}\n") return 1;
    s.host_memory_available=0;
    s.pressure.cpu=dioe::resources::PsiSample{dioe::resources::Stall{12.5,0,0,0},std::nullopt};
    s.pressure.io=dioe::resources::PsiSample{dioe::resources::Stall{std::numeric_limits<double>::infinity(),0,0,0},std::nullopt};
    s.affinity_cpus=4;
    s.filesystem_available_bytes=0;
    out.str("");
    write_observatory(out,s);
    if(out.str()!="{\"schema\":1,\"host_memory_available_bytes\":0,\"cpu_psi_some_avg10\":12.5,\"memory_psi_some_avg10\":null,\"io_psi_some_avg10\":null,\"affinity_cpus\":4,\"filesystem_available_bytes\":0,\"host_cpu_utilization_percent\":null,\"allocation_authorized\":false}\n") return 2;
    if(dioe::resources::filesystem_available("")) return 3;
    if(!dioe::resources::filesystem_available(".")) return 4;
    s.host_cpu_utilization_percent=25;
    out.str("");
    write_observatory(out,s);
    if(out.str().find("\"host_cpu_utilization_percent\":25,")==std::string::npos) return 5;
    s.host_cpu_utilization_percent=101;
    out.str("");
    write_observatory(out,s);
    if(out.str().find("\"host_cpu_utilization_percent\":null,")==std::string::npos) return 6;
    int reads=0, waits=0;
    using namespace std::chrono;
    auto read=[&]()->std::optional<dioe::resources::CpuSample>{
        dioe::resources::CpuSample v{};
        if(++reads==2){v[0]=25;v[3]=75;}
        return v;
    };
    auto wait=[&](milliseconds d){if(d==milliseconds(250)) ++waits;};
    if(sample_cpu(read,wait,milliseconds(99)) || reads || waits) return 7;
    auto result=sample_cpu(read,wait,milliseconds(250));
    if(!result || *result!=25 || reads!=2 || waits!=1) return 8;
    auto missing=[]()->std::optional<dioe::resources::CpuSample>{return std::nullopt;};
    if(sample_cpu(missing,wait,milliseconds(250)) || waits!=1) return 9;
    return 0;
}
