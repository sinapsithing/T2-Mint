#include "dioe/model_registry.hpp"
#include <utility>
namespace dioe {
std::optional<Format> format_of(const std::string& name) {
    auto dot=name.rfind('.');
    if(dot==std::string::npos) return {};
    auto ext=name.substr(dot);
    if(ext==".onnx") return Format::onnx;
    if(ext==".keras") return Format::keras;
    if(ext==".h5") return Format::h5;
    if(ext==".joblib") return Format::joblib;
    if(ext==".safetensors") return Format::safetensors;
    if(ext==".pkl") return Format::pickle;
    if(ext==".gguf") return Format::gguf;
    return {};
}
bool ModelRegistry::add(Model m) {
    if(m.id.empty() || m.id.size()>64 || m.filename.empty() || m.filename.size()>255 ||
       m.filename.find_first_of("/\\")!=std::string::npos ||
       m.filename.find('\0')!=std::string::npos || !m.memory_bytes || m.sha256.size()!=64 ||
       !format_of(m.filename) || models_.size()>=1024) return false;
    for(char c:m.id) if(!((c>='a'&&c<='z')||(c>='0'&&c<='9')||c=='-')) return false;
    for(char c:m.sha256) if(!((c>='0'&&c<='9')||(c>='a'&&c<='f'))) return false;
    auto id=m.id;
    return models_.emplace(std::move(id),std::move(m)).second;
}
bool ModelRegistry::reserve(const std::string& id,std::uint64_t available) {
    auto it=models_.find(id);
    if(reserved_ || it==models_.end() || it->second.memory_bytes>available) return false;
    auto format=format_of(it->second.filename);
    // Only plan reservations for candidate non-pickle formats. No deserialization.
    if(format!=Format::onnx && format!=Format::safetensors && format!=Format::gguf) return false;
    reserved_=id;
    return true;
}
}
