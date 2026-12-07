#pragma once
#include "descriptor.hpp"
#include <map>
#include <vector>
#include <type_traits>
#include <utility>
#include <chrono>
namespace dioe::resources {
// Single-owner registry. Time is local monotonic receipt time, not remote time.
class ResourcePublications {
public:
    using Clock=std::chrono::steady_clock;
    using Time=Clock::time_point;
    using Duration=Clock::duration;
    explicit ResourcePublications(std::size_t capacity,Duration ttl)
        : capacity_(capacity),ttl_(ttl) {}
    bool publish(NodeResourceDescriptor descriptor,Time now) {
        if(descriptor.id.empty() || ttl_<=Duration::zero()) return false;
        auto it=entries_.find(descriptor.id);
        if(it!=entries_.end()) {
            if(descriptor.sequence<=it->second.descriptor.sequence ||
               now<it->second.received) return false;
            it->second=Entry{std::move(descriptor),now};
            return true;
        }
        if(entries_.size()>=capacity_) return false;
        auto id=descriptor.id;
        entries_.emplace(std::move(id),Entry{std::move(descriptor),now});
        return true;
    }
    std::optional<NodeResourceDescriptor> lookup(const std::string& id,Time now) const {
        auto it=entries_.find(id);
        if(it==entries_.end() || now<it->second.received) return std::nullopt;
        // Unsigned difference avoids signed overflow for extreme clock values.
        using Rep=Duration::rep;
        using U=std::make_unsigned_t<Rep>;
        const U elapsed=static_cast<U>(now.time_since_epoch().count())-
                        static_cast<U>(it->second.received.time_since_epoch().count());
        if(elapsed>=static_cast<U>(ttl_.count())) return std::nullopt;
        return it->second.descriptor;
    }
    // Advisory candidates in deterministic ID order, never reservations.
    std::vector<NodeResourceDescriptor> match(const Request& request,Time now) const {
        std::vector<NodeResourceDescriptor> result;
        bool any=false;
        for(auto amount:request) if(amount) any=true;
        if(!any) return result;
        for(const auto& [id,entry]:entries_) {
            auto d=lookup(id,now);
            if(!d) continue;
            bool fits=true;
            for(std::size_t i=0;i<request.size();++i) {
                if(request[i] && (!d->available[i] || *d->available[i]<request[i])) {
                    fits=false;
                    break;
                }
            }
            if(fits) result.push_back(std::move(*d));
        }
        return result;
    }
private:
    struct Entry { NodeResourceDescriptor descriptor; Time received; };
    std::size_t capacity_;
    Duration ttl_;
    std::map<std::string,Entry> entries_;
};
}
