#pragma once
#include "publication.hpp"
namespace dioe::resources {
inline std::vector<NodeResourceDescriptor> live_matches(
    const ResourcePublications& resources,const dioe::Registry& nodes,
    const Request& request,ResourcePublications::Time now,
    ResourcePublications::Duration node_ttl) {
    std::vector<NodeResourceDescriptor> result;
    if(node_ttl<=ResourcePublications::Duration::zero()) return result;
    for(auto& candidate:resources.match(request,now)) {
        auto node=nodes.lookup(candidate.id,now,node_ttl);
        if(node && node->sequence==candidate.sequence)
            result.push_back(std::move(candidate));
    }
    return result;
}
}
