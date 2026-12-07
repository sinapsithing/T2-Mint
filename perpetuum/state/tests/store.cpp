#include "dioe/store.hpp"
#include <fstream>
#include <cstdlib>
#include <stdexcept>
#include <unistd.h>
int main() {
    char dir[]="/tmp/dioe-state-XXXXXX";
    if(!::mkdtemp(dir)) return 1;
    auto p=std::filesystem::path(dir)/"state.wal";
    try {
        { dioe::Store s(p); s.put("a","first"); s.put("a","second"); s.put("b",""); 
          bool locked=false; try { dioe::Store other(p); } catch(const std::runtime_error&) { locked=true; }
          if(!locked) return 2; }
        { dioe::Store s(p); if(s.get("a")!="second" || s.get("b")!="" || s.get("missing")) return 3; }
        { std::ofstream f(p,std::ios::app|std::ios::binary); f.put('x'); }
        auto size=std::filesystem::file_size(p);
        bool refused=false; try { dioe::Store s(p); } catch(const std::runtime_error&) { refused=true; }
        if(!refused || std::filesystem::file_size(p)!=size) return 4;
        std::filesystem::remove_all(dir);
    } catch(...) { std::filesystem::remove_all(dir); return 5; }
}
