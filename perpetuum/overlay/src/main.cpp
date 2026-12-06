#include <iostream>
#include <string_view>
#include <filesystem>
#include <system_error>
int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "usage: dioe-overlay plan|preflight\n";
        return 2;
    }
    const std::string_view command{argv[1]};
    if (command == "plan") {
        std::cout << "mode=read-only\nphase=inventory\nphase=validate-manifest\nphase=stage-overlay\nphase=verify\n";
        return 0;
    }
    if (command == "preflight") {
        std::error_code ec;
        const auto space = std::filesystem::space(".", ec);
        if (ec) { std::cerr << ec.message() << '\n'; return 1; }
        std::cout << "available_bytes=" << space.available << '\n';
        return 0;
    }
    std::cerr << "unsupported command; no changes made\n";
    return 2;
}
