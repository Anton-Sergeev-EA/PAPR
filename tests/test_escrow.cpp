#include "papr/papr.hpp"
#include <limits>
#include <string_view>

namespace {
using namespace papr;
using namespace std::chrono_literals;

bool check(std::string_view name) {
    constexpr Deal::Time start{};
    constexpr auto deadline = start + 10s;
    constexpr Terms terms{100, 200};
    constexpr auto max = std::numeric_limits<Amount>::max();
    constexpr std::array<std::uint8_t, 1> data{42};
    const auto expected = commit({}, data);
    Deal deal({}, expected, deadline);
    if (name == "unbonded")
        return settle(deal, start) == Settlement{NoAllocation::unbonded};
    if (name == "invalid")
        return bond(deal, {0, 1}, start) == BondStatus::invalid_terms &&
               bond(deal, {1, 0}, start) == BondStatus::invalid_terms &&
               bond(deal, terms, start) == BondStatus::locked;
    if (name == "limits")
        return bond(deal, {max, 1}, start) == BondStatus::overflow &&
               bond(deal, {1, max / 2 + 1}, start) == BondStatus::overflow &&
               bond(deal, {max - 2, 1}, start) == BondStatus::locked &&
               settle(deal, deadline) == Settlement{Allocation{Outcome::refunded, max - 1, 1}};
    if (name == "closed") {
        Deal late({}, expected, deadline);
        return bond(late, terms, deadline) == BondStatus::closed &&
               reveal(deal, data, start) == RevealStatus::accepted &&
               bond(deal, terms, start) == BondStatus::closed;
    }
    if (name == "conservation") {
        for (Amount price = 1; price <= 16; ++price)
            for (Amount collateral = 1; collateral <= 32; ++collateral)
                for (bool deliver : {false, true}) {
                    Deal sample({}, expected, deadline);
                    if (bond(sample, {price, collateral}, start) != BondStatus::locked)
                        return false;
                    if (deliver && reveal(sample, data, start) != RevealStatus::accepted)
                        return false;
                    auto result = settle(sample, deadline);
                    auto shares = std::get_if<Allocation>(&result);
                    if (!shares || shares->requester + shares->executor != price + 2 * collateral)
                        return false;
                }
        return true;
    }
    if (bond(deal, terms, start) != BondStatus::locked)
        return false;
    const Settlement paid = Allocation{Outcome::delivered, 200, 300};
    const Settlement refund = Allocation{Outcome::refunded, 300, 200};
    if (name == "locked")
        return bond(deal, {9, 9}, start) == BondStatus::already_locked &&
               settle(deal, deadline) == refund;
    if (name == "delivered")
        return reveal(deal, data, start) == RevealStatus::accepted &&
               settle(deal, deadline + 1s) == paid &&
               settle(deal, deadline + 2s) == Settlement{NoAllocation::already_settled};
    if (name == "timeout")
        return settle(deal, deadline - 1ms) == Settlement{NoAllocation::awaiting_delivery} &&
               settle(deal, deadline) == refund &&
               reveal(deal, data, deadline) == RevealStatus::expired &&
               settle(deal, deadline) == Settlement{NoAllocation::already_settled};
    if (name == "retry")
        return reveal(deal, {}, start) == RevealStatus::mismatch &&
               settle(deal, start) == Settlement{NoAllocation::awaiting_delivery} &&
               reveal(deal, data, start + 1s) == RevealStatus::accepted &&
               settle(deal, start + 1s) == paid;
    return false;
}
} // namespace
int main(int argc, char **argv) { return argc == 2 && check(argv[1]) ? 0 : 1; }
