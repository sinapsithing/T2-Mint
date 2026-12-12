#include "../admission/reservations.hpp"
#include <chrono>
#include <thread>
using namespace dioe::resources;
using namespace std::chrono_literals;
int main() {
    Budget b;
    Reservations ledger(b);
    if(ledger.reserve("a",{1,10,0,0})!=Decision::defer) return 1;
    if(!ledger.refresh(1,{100,100,0,0},1h)) return 2;
    if(ledger.reserve("a",{1,80,0,0})!=Decision::admit) return 3;
    if(!ledger.refresh(2,{100,50,0,0},1h)) return 4;
    if(ledger.snapshot().reserved[1]!=80) return 5;
    if(ledger.reserve("b",{1,1,0,0})!=Decision::deny) return 6;
    if(ledger.refresh(1,{100,1000,0,0},1h)) return 7;
    if(ledger.refresh(3,{100,1000,0,0},0ms)) return 8;
    if(!ledger.release("a")) return 9;
    if(!ledger.refresh(3,{100,100,0,0},1ms)) return 10;
    std::this_thread::sleep_for(20ms);
    if(ledger.snapshot().fresh) return 11;
    if(ledger.reserve("c",{1,1,0,0})!=Decision::defer) return 12;
    return 0;
}
