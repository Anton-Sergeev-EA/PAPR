#pragma once
#include "papr/deal.hpp"
#include "papr/error.hpp"
#include "papr/receipt.hpp"
#include "papr/types.hpp"

namespace papr {
// Both operations throw CryptoError if the digest backend fails.
[[nodiscard]] Commitment commit(const DealId &deal, Bytes result);
// The caller must authenticate the original commitment independently.
[[nodiscard]] bool reveal(const DealId &deal, const Commitment &expected, Bytes result);
} // namespace papr
