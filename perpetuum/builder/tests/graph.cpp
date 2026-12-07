#include "dioe/graph.hpp"
#include <stdexcept>
using namespace dioe;
int main() {
    if(build_waves({{"a",{}},{"b",{}},{"c",{"a","b"}}})!=Waves{{"a","b"},{"c"}}) return 1;
    if(!build_waves({}).empty()) return 2;
    for(const Graph& g:std::vector<Graph>{{{"a",{"a"}}},{{"a",{"b"}}},{{"a",{"b"}},{"b",{"a"}}},{{"a",{}},{"b",{"a","a"}}}}) {
        try { build_waves(g); return 3; } catch(const std::invalid_argument&) {}
    }
    return 0;
}
