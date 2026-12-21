#include "papr/papr.hpp"

namespace papr {
RevealStatus reveal(Deal &deal, Bytes result, Deal::Time received_at) {
    if (deal.state_ == DealState::verified)
        return RevealStatus::already_verified;
    if (deal.state_ == DealState::expired || received_at >= deal.deadline_) {
        deal.state_ = DealState::expired;
        return RevealStatus::expired;
    }

    // Corrupted transport must not consume the only opportunity to deliver.
    if (!reveal(deal.id_, deal.expected_, result))
        return RevealStatus::mismatch;

    deal.state_ = DealState::verified;
    return RevealStatus::accepted;
}
} // namespace papr
