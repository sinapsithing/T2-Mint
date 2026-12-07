#pragma once
#include "policy.hpp"
#include <mutex>
#include <chrono>
#include <map>
#include <string>
namespace dioe::resources {
class Reservations {
    std::mutex mutex_;
    Budget budget_;
    using Clock = std::chrono::steady_clock;
    Clock::time_point expires_ = Clock::time_point::max();
    std::uint64_t sequence_ = 0;
    std::map<std::string, Request> entries_;
public:
    explicit Reservations(Budget budget): budget_(budget) {}
    bool refresh(std::uint64_t sequence, const std::array<std::optional<Amount>,4>& available,
                 std::chrono::milliseconds ttl) {
        std::lock_guard lock(mutex_);
        if(sequence <= sequence_ || ttl <= std::chrono::milliseconds::zero() ||
           ttl > std::chrono::hours(1)) return false;
        sequence_ = sequence;
        budget_.available = available;
        budget_.fresh = true;
        expires_ = Clock::now() + ttl;
        return true;
    }
    Decision reserve(const std::string& id, const Request& request) {
        std::lock_guard lock(mutex_);
        if(id.empty() || id.size()>128 || entries_.contains(id) || entries_.size()>=4096)
            return Decision::deny;
        if(Clock::now() >= expires_) budget_.fresh=false;
        auto decision=evaluate(request,budget_);
        if(decision!=Decision::admit) return decision;
        entries_.emplace(id,request);
        for(unsigned i=0;i<request.size();++i) budget_.reserved[i]+=request[i];
        return decision;
    }
    bool release(const std::string& id) {
        std::lock_guard lock(mutex_);
        auto it=entries_.find(id);
        if(it==entries_.end()) return false;
        for(unsigned i=0;i<it->second.size();++i) budget_.reserved[i]-=it->second[i];
        entries_.erase(it);
        return true;
    }
    Budget snapshot() {
        std::lock_guard lock(mutex_);
        if(Clock::now() >= expires_) budget_.fresh=false;
        return budget_;
    }
};
}
