#include <csignal>
#include <chrono>
#include <iostream>
#include <string_view>
#include <thread>

namespace {
volatile std::sig_atomic_t stopping = 0;
void stop(int) { stopping = 1; }
}
int main(int argc, char** argv) {
    if (argc == 2 && std::string_view(argv[1]) == "--version") {
        std::cout << "dioe-supervisor 0.1-dev\n";
        return 0;
    }
    if (argc != 1) return 2;
    if (std::signal(SIGTERM, stop) == SIG_ERR ||
        std::signal(SIGINT, stop) == SIG_ERR) return 3;
    std::cout << "dioe-supervisor: lifecycle ready; no workers attached" << std::endl;
    while (!stopping) std::this_thread::sleep_for(std::chrono::milliseconds(100));
    std::cout << "dioe-supervisor: stopped" << std::endl;
    return 0;
}
