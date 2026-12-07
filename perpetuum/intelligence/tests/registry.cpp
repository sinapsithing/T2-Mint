#include "dioe/model_registry.hpp"
int main() {
    using namespace dioe;
    ModelRegistry r;
    Model m{"small","small.onnx",std::string(64,'a'),1024};
    if(!r.add(m) || r.add(m) || r.reserve("small",1023)) return 1;
    if(!r.reserve("small",1024) || r.reserve("small",2048)) return 2;
    r.release();
    for(auto name:{"x.keras","x.h5","x.joblib","x.pkl"}) {
        ModelRegistry q;
        if(!q.add({"x",name,m.sha256,1}) || q.reserve("x",100)) return 3;
    }
    if(r.add({"bad","../x.onnx",m.sha256,1}) || r.add({"bad","x.onnx","bad",1})) return 4;
    if(!r.add({"safe","x.safetensors",m.sha256,1}) || !r.reserve("safe",1)) return 5;
    return 0;
}
