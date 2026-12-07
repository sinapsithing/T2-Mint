#include "../telemetry/scope.hpp"
using namespace dioe::resources;
int main() {
    const std::string mount="29 23 0:26 / /sys/fs/cgroup rw - cgroup2 cgroup rw\n";
    auto discover=[&](const std::string& member,const std::string& table){
        std::istringstream a(member),b(table);
        return discover_visible_group(a,b);
    };
    if(discover("0::/slice/worker\n",mount)!=fs::path("/sys/fs/cgroup/slice/worker")) return 1;
    if(discover("0::/\n",mount)!=fs::path("/sys/fs/cgroup/")) return 2;
    if(discover("0::/../escape\n",mount)) return 3;
    if(discover("0::/a\n0::/b\n",mount)) return 4;
    if(discover("0::/a\n",mount+mount)) return 5;
    if(discover("0::/a\n","29 23 0:26 /hidden /sys/fs/cgroup rw - cgroup2 cgroup rw\n")) return 6;
    if(discover("0::/a\n","")) return 7;
    auto live=collect_process_memory();
    if(live.sample.trusted_scope || new_memory_budget(live.sample,0,0) ||
       live.finished<live.started) return 8;
    return 0;
}
