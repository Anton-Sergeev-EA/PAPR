#include "papr/papr.hpp"
#include <string_view>
#include <type_traits>

namespace {
using namespace papr;
using namespace std::chrono_literals;
static_assert(!std::is_copy_constructible_v<Deal> && !std::is_move_constructible_v<Deal>);

bool check(std::string_view name) {
    const DealId id{{1}};
    const std::array<std::uint8_t, 2> original{1, 2}, altered{1, 3};
    auto expected = commit(id, original);
    constexpr auto deadline = Deal::Time{} + 10s;
    constexpr auto early = deadline - 1ms;
    Deal deal(id, expected, deadline);
    if (name == "pinned") {
        expected = commit(id, altered);
        return reveal(id, expected, altered) &&
               reveal(deal, altered, early) == RevealStatus::mismatch &&
               deal.state() == DealState::committed &&
               reveal(deal, original, early) == RevealStatus::accepted &&
               deal.state() == DealState::verified;
    }
    if (name == "replay")
        return reveal(deal, original, early) == RevealStatus::accepted &&
               reveal(deal, original, early) == RevealStatus::already_verified &&
               reveal(deal, altered, deadline) == RevealStatus::already_verified &&
               deal.state() == DealState::verified;
    if (name == "deadline")
        return reveal(deal, original, deadline) == RevealStatus::expired &&
               reveal(deal, original, early) == RevealStatus::expired &&
               deal.state() == DealState::expired;
    if (name == "late")
        return reveal(deal, altered, early) == RevealStatus::mismatch &&
               reveal(deal, original, deadline + 1ms) == RevealStatus::expired;
    if (name == "wrong_id") {
        Deal other(DealId{{2}}, expected, deadline);
        return reveal(other, original, early) == RevealStatus::mismatch &&
               other.state() == DealState::committed;
    }
    return false;
}
} // namespace
int main(int argc, char **argv) { return argc == 2 && check(argv[1]) ? 0 : 1; }
