#pragma once
#include "../admission/policy.hpp"
#include "../../communication/include/dioe/registry.hpp"
namespace dioe::resources {
// Identity and sequence originate in the communication registry.
// Resource availability must be supplied separately from hardware capacity.
struct NodeResourceDescriptor {
    std::string id;
    std::uint64_t sequence;
    std::array<std::optional<Amount>,4> available{};
};
inline std::optional<NodeResourceDescriptor> describe_node(
    const dioe::Node& node, const Budget& budget) {
    if(node.id.empty() || !budget.fresh) return std::nullopt;
    NodeResourceDescriptor result{node.id,node.sequence,{}};
    for(std::size_t i=0;i<result.available.size();++i) {
        if(!budget.available[i]) continue;
        const auto cap=*budget.available[i];
        if(budget.reserved[i]>cap) return std::nullopt;
        result.available[i]=cap-budget.reserved[i];
    }
    return result;
}
}
