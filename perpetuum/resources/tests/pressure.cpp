#include "../prediction/pressure/pressure_policy.hpp"
using namespace dioe::resources;
int main() {
    const std::string some="some avg10=12.50 avg60=2.00 avg300=0.01 total=12345\n";
    const std::string full="full avg10=0.00 avg60=0.00 avg300=0.00 total=0\n";
    auto parse=[](const std::string& s){std::istringstream in(s);return parse_psi(in);};
    auto p=parse(some+full);
    if(!p || !p->some || !p->full || p->some->avg10!=12.5 || p->some->total_us!=12345) return 1;
    auto cpu=parse(some);
    if(!cpu || cpu->full || parse(some+some) || parse(full) || parse("")) return 2;
    if(parse("some avg10=101 avg60=0 avg300=0 total=1\n") ||
       parse("some avg10=0 avg60=0 avg300=0 total=-1\n")) return 3;
    if(classify_pressure(0)!=Pressure::normal || classify_pressure(10)!=Pressure::elevated ||
       classify_pressure(30)!=Pressure::critical || classify_pressure(std::nullopt)!=Pressure::unknown ||
       classify_pressure(20,30,10)!=Pressure::unknown) return 4;
    auto live=collect_host_pressure();
    if(live.cpu && !live.cpu->some) return 5;
    return 0;
}
