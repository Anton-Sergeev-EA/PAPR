#include "papr/deal.hpp"
#include <limits>

namespace papr {
BondStatus bond(Deal &deal, Terms terms, Deal::Time now) noexcept {
    if (deal.state_ != DealState::committed || now >= deal.deadline_)
        return BondStatus::closed;
    if (deal.terms_)
        return BondStatus::already_locked;
    if (terms.price == 0 || terms.collateral_per_party == 0)
        return BondStatus::invalid_terms;
    // Require the entire pool to fit, even when each individual share fits.
    if (terms.collateral_per_party > (std::numeric_limits<Amount>::max() - terms.price) / 2)
        return BondStatus::overflow;
    deal.terms_ = terms;
    return BondStatus::locked;
}

Settlement settle(Deal &deal, Deal::Time now) noexcept {
    if (!deal.terms_)
        return NoAllocation::unbonded;
    if (deal.settled_)
        return NoAllocation::already_settled;
    if (deal.state_ == DealState::committed) {
        if (now < deal.deadline_)
            return NoAllocation::awaiting_delivery;
        deal.state_ = DealState::expired;
    }

    const auto [price, collateral] = *deal.terms_;
    deal.settled_ = true;
    if (deal.state_ == DealState::verified)
        return Allocation{Outcome::delivered, collateral, collateral + price};
    // Expiry gives no evidence of fault. Return each party's original deposit.
    return Allocation{Outcome::refunded, collateral + price, collateral};
}
} // namespace papr
