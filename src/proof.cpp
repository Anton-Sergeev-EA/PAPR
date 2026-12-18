#include "crypto.hpp"
#include "papr/papr.hpp"

namespace papr {
Commitment commit(const DealId &deal, Bytes result) { return detail::hash_result(deal, result); }

bool reveal(const DealId &deal, const Commitment &expected, Bytes result) {
    return commit(deal, result) == expected;
}
} // namespace papr
