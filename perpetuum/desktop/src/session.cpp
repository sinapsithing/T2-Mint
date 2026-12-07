#include "dioe/session.hpp"
#include <cstdlib>
#include <iostream>
static std::string_view env(const char* key) {
    const char* value=std::getenv(key);
    return value ? value : "";
}
int main() {
    using namespace dioe::desktop;
    std::cout << name(detect({env("XDG_CURRENT_DESKTOP"),env("XDG_SESSION_TYPE"),
                              env("DISPLAY"),env("WAYLAND_DISPLAY")})) << '\n';
}
