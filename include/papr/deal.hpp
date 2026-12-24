#pragma once
#include "papr/escrow.hpp"
#include "papr/types.hpp"
#include <chrono>
#include <optional>

namespace papr {
enum class DealState { committed, verified, expired };
enum class RevealStatus { accepted, mismatch, expired, already_verified };

// One owner per authenticated commitment. Serialize all calls on that owner.
class Deal final {
  public:
    using Time = std::chrono::steady_clock::time_point;
    Deal(DealId id, Commitment expected, Time deadline)
        : id_(id), expected_(expected), deadline_(deadline) {}
    Deal(const Deal &) = delete;
    Deal &operator=(const Deal &) = delete;

    [[nodiscard]] DealState state() const noexcept { return state_; }

  private:
    const DealId id_;
    const Commitment expected_;
    const Time deadline_;
    DealState state_ = DealState::committed;

    std::optional<Terms> terms_;
    bool settled_ = false;

    friend struct Receipt;
    friend BondStatus bond(Deal &, Terms, Time) noexcept;
    friend Settlement settle(Deal &, Time) noexcept;
    friend RevealStatus reveal(Deal &, Bytes, Time);
};

// received_at is the local arrival time of the complete payload.
[[nodiscard]] RevealStatus reveal(Deal &deal, Bytes result, Deal::Time received_at);
// Local accounting only. Neither operation contacts a payment channel.
[[nodiscard]] BondStatus bond(Deal &deal, Terms terms, Deal::Time now) noexcept;
[[nodiscard]] Settlement settle(Deal &deal, Deal::Time now) noexcept;
} // namespace papr
