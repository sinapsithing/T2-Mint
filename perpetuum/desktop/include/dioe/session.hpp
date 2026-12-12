#pragma once
#include <string_view>
namespace dioe::desktop {
enum class Session { headless, mate_x11, mate_wayland, other };
struct Environment {
    std::string_view desktop, session_type, display, wayland_display;
};
inline Session detect(Environment e) {
    if(e.display.empty() && e.wayland_display.empty()) return Session::headless;
    bool mate=false;
    for(auto remaining=e.desktop; !remaining.empty();) {
        auto end=remaining.find(':');
        auto token=remaining.substr(0,end);
        if(token=="MATE" || token=="mate") mate=true;
        if(end==std::string_view::npos) break;
        remaining.remove_prefix(end+1);
    }
    if(!mate) return Session::other;
    if(e.session_type=="x11" && !e.display.empty()) return Session::mate_x11;
    if(e.session_type=="wayland" && !e.wayland_display.empty()) return Session::mate_wayland;
    return Session::other;
}
inline std::string_view name(Session s) {
    switch(s) {
        case Session::headless: return "headless";
        case Session::mate_x11: return "mate-x11";
        case Session::mate_wayland: return "mate-wayland";
        default: return "other";
    }
}
}
