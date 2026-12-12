#pragma once
#include <map>
#include <string>
#include <optional>
#include <filesystem>
namespace dioe {
class Store {
    int fd_ = -1;
    bool poisoned_ = false;
    std::map<std::string,std::string> data_;
public:
    explicit Store(const std::filesystem::path& path);
    ~Store();
    Store(const Store&) = delete;
    Store& operator=(const Store&) = delete;
    void put(const std::string& key, const std::string& value);
    std::optional<std::string> get(const std::string& key) const;
};
}
