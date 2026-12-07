#include "../telemetry/cgroup_collector.hpp"
#include <cstdlib>
using namespace dioe::resources;
int main() {
    char name[]="/tmp/dioe-cgroup-XXXXXX";
    if(!mkdtemp(name)) return 1;
    fs::path root(name);
    struct Cleanup { fs::path path; ~Cleanup(){std::error_code ec;fs::remove_all(path,ec);} } cleanup{root};
    auto child=root/"child";
    fs::create_directory(child);
    std::ofstream(root/"memory.max")<<"1000";
    std::ofstream(root/"memory.current")<<"900";
    std::ofstream(child/"memory.max")<<"800";
    std::ofstream(child/"memory.current")<<"100";
    if(visible_memory_headroom(root,child)!=100) return 2;
    std::ofstream(root/"memory.max")<<"max";
    if(visible_memory_headroom(root,child)!=700) return 3;
    auto sample=collect_visible_memory(root,child);
    if(sample.sample.cgroup_headroom!=700 || sample.sample.trusted_scope ||
       new_memory_budget(sample.sample,0,0)) return 4;
    std::ofstream(child/"memory.current")<<"900";
    if(visible_memory_headroom(root,child)!=0) return 5;
    fs::remove(child/"memory.current");
    if(visible_memory_headroom(root,child)) return 6;
    if(visible_memory_headroom(child,root)) return 7;
    return 0;
}
