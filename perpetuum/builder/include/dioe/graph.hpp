#pragma once
#include <string>
#include <vector>
#include <map>
namespace dioe {
using Graph = std::map<std::string,std::vector<std::string>>;
using Waves = std::vector<std::vector<std::string>>;
Waves build_waves(const Graph& graph);
}
