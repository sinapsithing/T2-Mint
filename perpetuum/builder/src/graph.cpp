#include "dioe/graph.hpp"
#include <set>
#include <stdexcept>
namespace dioe {
Waves build_waves(const Graph& graph) {
    std::map<std::string,std::set<std::string>> pending;
    for (const auto& [id,deps]:graph) {
        if(id.empty()) throw std::invalid_argument("empty module");
        auto& edges=pending[id];
        for(const auto& dep:deps) {
            if(!graph.contains(dep)) throw std::invalid_argument("unknown dependency: "+dep);
            if(!edges.insert(dep).second) throw std::invalid_argument("duplicate dependency");
        }
    }
    Waves result;
    while(!pending.empty()) {
        std::vector<std::string> ready;
        for(const auto& [id,deps]:pending) if(deps.empty()) ready.push_back(id);
        if(ready.empty()) throw std::invalid_argument("dependency cycle");
        for(const auto& id:ready) pending.erase(id);
        for(auto& [id,deps]:pending) for(const auto& done:ready) deps.erase(done);
        result.push_back(ready);
    }
    return result;
}
}
