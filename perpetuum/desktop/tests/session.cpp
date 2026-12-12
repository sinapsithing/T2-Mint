#include "dioe/session.hpp"
using namespace dioe::desktop;
int main() {
    if(detect({"MATE","x11",":0",""})!=Session::mate_x11) return 1;
    if(detect({"GNOME:MATE","wayland",":0","wayland-0"})!=Session::mate_wayland) return 2;
    if(detect({"MATE","x11","",""})!=Session::headless) return 3;
    if(detect({"NOTMATE","x11",":0",""})!=Session::other) return 4;
    if(detect({"MATE","wayland",":0",""})!=Session::other) return 5;
    if(detect({"mate","x11",":1",""})!=Session::mate_x11) return 6;
    if(name(Session::headless)!="headless") return 7;
    return 0;
}
