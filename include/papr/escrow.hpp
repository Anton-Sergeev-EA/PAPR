#pragma once
#include <cstdint>
#include <variant>

namespace papr {
// All amounts are simulated integer units in the same denomination.
using Amount = std::uint64_t;
struct Terms {
    Amount price;
    Amount collateral_per_party;
};
enum class BondStatus { locked, invalid_terms, overflow, already_locked, closed };
enum class NoAllocation { unbonded, awaiting_delivery, already_settled };
enum class Outcome { delivered, refunded };
struct Allocation {
    Outcome outcome;
    Amount requester;
    Amount executor;
    bool operator==(const Allocation &) const = default;
};
using Settlement = std::variant<NoAllocation, Allocation>;
} // namespace papr
