#pragma once
#include "policy.hpp"
#include <mutex>
#include <map>
#include <string>
namespace dioe::resources {
class Reservations {
    std::mutex mutex_;
    Budget budget_;
    std::map<std::string, Request> entries_;
public:
    explicit Reservations(Budget budget): budget_(budget) {}
    Decision reserve(const std::string& id, const Request& request) {
        std::lock_guard lock(mutex_);
        if(id.empty() || id.size()>128 || entries_.contains(id) || entries_.size()>=4096)
            return Decision::deny;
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
        return budget_;
    }
};
}
