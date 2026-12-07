#pragma once
#include <array>
#include <cstdint>
#include <optional>
namespace dioe::resources {
enum class Decision { admit, deny, defer };
using Amount = std::uint64_t;
// CPU millicores, RAM bytes, VRAM bytes, storage bytes.
using Request = std::array<Amount,4>;
struct Budget {
    std::array<std::optional<Amount>,4> available{};
    Request reserved{};
    bool fresh = false;
};
constexpr Decision evaluate(const Request& request, const Budget& budget) noexcept {
    bool requested = false;
    bool unknown = !budget.fresh;
    for (unsigned i=0; i<request.size(); ++i) {
        if (!request[i]) continue;
        requested = true;
        if (!budget.fresh || !budget.available[i]) { unknown = true; continue; }
        const auto cap = *budget.available[i];
        if (budget.reserved[i] > cap || request[i] > cap-budget.reserved[i])
            return Decision::deny;
    }
    if (!requested) return Decision::deny;
    return unknown ? Decision::defer : Decision::admit;
}
}
