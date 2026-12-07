#pragma once
#include "resource_sample.hpp"
#include <cstddef>
namespace dioe::resources {
template<std::size_t Capacity>
class ResourceHistory {
    static_assert(Capacity>0 && Capacity<=65536);
    std::array<ResourceSample,Capacity> samples_{};
    std::size_t next_=0, size_=0;
public:
    constexpr std::size_t size() const noexcept { return size_; }
    constexpr std::size_t capacity() const noexcept { return Capacity; }
    // Single owner; external synchronization required for concurrent access.
    bool push(const ResourceSample& sample) noexcept {
        if(sample.sequence==0) return false;
        if(size_) {
            const auto& last=samples_[(next_+Capacity-1)%Capacity];
            if(sample.sequence<=last.sequence || sample.measured<last.measured)
                return false;
        }
        samples_[next_]=sample;
        next_=(next_+1)%Capacity;
        if(size_<Capacity) ++size_;
        return true;
    }
    // Copy out in chronological order; never expose overwritten references.
    std::optional<ResourceSample> at(std::size_t index) const noexcept {
        if(index>=size_) return std::nullopt;
        return samples_[(next_+Capacity-size_+index)%Capacity];
    }
};
}
