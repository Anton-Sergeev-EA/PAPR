#pragma once
#include "papr/deal.hpp"
#include <openssl/types.h>

namespace papr {
using HolderId = std::array<std::uint8_t, 32>;
using Signature = std::array<std::uint8_t, 64>;

struct Receipt {
    DealId deal;
    Commitment result;
    HolderId holder;
    Signature previous;
    Signature signature;

    // The issuer authorizes the statement explicitly and retains ownership of the key.
    [[nodiscard]] static std::optional<Receipt> issue(const Deal &deal, const HolderId &holder,
                                                      EVP_PKEY &issuer,
                                                      const Signature &previous = {});
};

// The caller pins the issuer and holder independently of the presented receipts.
[[nodiscard]] bool verify_chain(std::span<const Receipt> receipts, const HolderId &holder,
                                EVP_PKEY &issuer);
} // namespace papr
