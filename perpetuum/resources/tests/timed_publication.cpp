#include "../admission/reservations.hpp"
#include <thread>
using namespace dioe::resources;
using namespace std::chrono_literals;
int main() {
    using Clock = std::chrono::steady_clock;
    Reservations r(Budget{});
    MemorySample s{1000,800,true,true};
    auto now=Clock::now();
    if(r.publish_timed_memory(1,s,0,now-2h,1h)) return 1;
    if(r.publish_timed_memory(1,s,0,now+2h,1h)) return 2;
    if(!r.publish_timed_memory(1,s,0,now,1h)) return 3;
    if(r.reserve("a",{0,100,0,0})!=Decision::admit) return 4;
    if(r.publish_timed_memory(1,s,0,now,1h)) return 5;
    auto measured=Clock::now()-900ms;
    if(!r.publish_timed_memory(2,s,0,measured,2s)) return 6;
    std::this_thread::sleep_until(measured+2s);
    if(r.snapshot().fresh) return 7;
    if(r.reserve("b",{0,1,0,0})!=Decision::defer) return 8;
    if(!r.release("a")) return 9;
    return 0;
}
