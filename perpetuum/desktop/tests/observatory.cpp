#include "dioe/observatory.hpp"
#include <limits>
using namespace dioe::desktop;
int main() {
    Observatory s{};
    std::ostringstream out;
    write_observatory(out,s);
    if(out.str()!="{\"schema\":1,\"host_memory_available_bytes\":null,\"cpu_psi_some_avg10\":null,\"memory_psi_some_avg10\":null,\"io_psi_some_avg10\":null,\"affinity_cpus\":null,\"filesystem_available_bytes\":null,\"allocation_authorized\":false}\n") return 1;
    s.host_memory_available=0;
    s.pressure.cpu=dioe::resources::PsiSample{dioe::resources::Stall{12.5,0,0,0},std::nullopt};
    s.pressure.io=dioe::resources::PsiSample{dioe::resources::Stall{std::numeric_limits<double>::infinity(),0,0,0},std::nullopt};
    s.affinity_cpus=4;
    s.filesystem_available_bytes=0;
    out.str("");
    write_observatory(out,s);
    if(out.str()!="{\"schema\":1,\"host_memory_available_bytes\":0,\"cpu_psi_some_avg10\":12.5,\"memory_psi_some_avg10\":null,\"io_psi_some_avg10\":null,\"affinity_cpus\":4,\"filesystem_available_bytes\":0,\"allocation_authorized\":false}\n") return 2;
    if(dioe::resources::filesystem_available("")) return 3;
    if(!dioe::resources::filesystem_available(".")) return 4;
    return 0;
}
