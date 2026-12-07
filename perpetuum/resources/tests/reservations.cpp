#include "../admission/reservations.hpp"
#include <thread>
#include <atomic>
using namespace dioe::resources;
int main() {
    Budget b;
    b.fresh=true;
    b.available={1000,1024,0,0};
    Reservations ledger(b);
    std::atomic<int> admitted{0};
    auto run=[&](const char* id) {
        if(ledger.reserve(id,{1000,1024,0,0})==Decision::admit) ++admitted;
    };
    std::thread a(run,"a"), c(run,"c");
    a.join(); c.join();
    if(admitted!=1 || ledger.snapshot().reserved[1]!=1024) return 1;
    if(ledger.reserve("a",{1,1,0,0})!=Decision::deny) return 2;
    if(ledger.release("a")==ledger.release("c")) return 3;
    if(ledger.snapshot().reserved[1]!=0) return 4;
    if(ledger.release("missing")) return 5;
    if(ledger.reserve("next",{1000,1024,0,0})!=Decision::admit) return 6;
    if(ledger.reserve("next",{0,0,0,0})!=Decision::deny) return 7;
    return 0;
}
