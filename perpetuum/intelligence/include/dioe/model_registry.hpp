#pragma once
#include <cstdint>
#include <map>
#include <optional>
#include <string>
namespace dioe {
enum class Format { onnx, keras, h5, joblib, safetensors, pickle, gguf };
std::optional<Format> format_of(const std::string& filename);
struct Model {
    std::string id, filename, sha256;
    std::uint64_t memory_bytes;
};
class ModelRegistry {
    std::map<std::string, Model> models_;
    std::optional<std::string> reserved_;
public:
    bool add(Model model);
    bool reserve(const std::string& id, std::uint64_t available_bytes);
    void release() noexcept { reserved_.reset(); }
    const std::optional<std::string>& reservation() const noexcept { return reserved_; }
};
}
