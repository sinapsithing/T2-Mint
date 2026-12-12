#include "../prediction/models/predictor.hpp"
using namespace dioe::resources;
int main() {
    WorkloadProfiles profiles;
    PeakBaseline baseline;
    const Predictor& model=baseline;
    Request ceilings{2000,10000,5000,10000};
    if(validate_prediction(model.predict(*profiles.profile(Workload::compiler)),ceilings)) return 1;
    if(!profiles.observe({Workload::compiler,{1000,8000,std::nullopt,0}}) ||
       !profiles.observe({Workload::compiler,{1500,4000,std::nullopt,0}})) return 2;
    auto prediction=model.predict(*profiles.profile(Workload::compiler));
    if(prediction.estimated_usage[0]!=1500 || prediction.estimated_usage[1]!=8000 ||
       prediction.estimated_usage[2] || prediction.estimated_usage[3]!=0) return 3;
    if(!validate_prediction(prediction,ceilings)) return 4;
    ceilings[1]=7999;
    if(validate_prediction(prediction,ceilings)) return 5;
    return 0;
}
