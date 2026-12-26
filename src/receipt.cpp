#include "papr/receipt.hpp"
#include "papr/error.hpp"
#include <algorithm>
#include <memory>
#include <openssl/evp.h>
#include <set>
#include <string_view>

namespace papr {
namespace {
// Serialize fields explicitly so compiler padding never becomes part of the signature.
auto message(const Receipt &r) {
    constexpr std::string_view domain = "PAPR/delivered/v1";
    std::array<std::uint8_t, domain.size() + 32 + 32 + 32 + 64> out{};
    auto next = std::copy(domain.begin(), domain.end(), out.begin());
    for (Bytes field :
         {Bytes(r.deal.bytes), Bytes(r.result.digest), Bytes(r.holder), Bytes(r.previous)})
        next = std::copy(field.begin(), field.end(), next);
    return out;
}

auto context() {
    std::unique_ptr<EVP_MD_CTX, decltype(&EVP_MD_CTX_free)> ctx(EVP_MD_CTX_new(), EVP_MD_CTX_free);
    if (!ctx)
        throw CryptoError("Receipt context allocation failed");
    return ctx;
}
} // namespace

std::optional<Receipt> Receipt::issue(const Deal &deal, const HolderId &holder, EVP_PKEY &issuer,
                                      const Signature &previous) {
    if (!deal.settled_ || deal.state_ != DealState::verified)
        return std::nullopt;
    Receipt r{deal.id_, deal.expected_, holder, previous, {}};
    const auto bytes = message(r);
    auto ctx = context();
    auto size = r.signature.size();
    if (EVP_PKEY_is_a(&issuer, "ED25519") != 1 ||
        EVP_DigestSignInit(ctx.get(), nullptr, nullptr, nullptr, &issuer) != 1 ||
        EVP_DigestSign(ctx.get(), r.signature.data(), &size, bytes.data(), bytes.size()) != 1 ||
        size != r.signature.size())
        throw CryptoError("Ed25519 receipt signing failed");
    return r;
}

bool verify_chain(std::span<const Receipt> receipts, const HolderId &holder, EVP_PKEY &issuer) {
    if (receipts.empty() || EVP_PKEY_is_a(&issuer, "ED25519") != 1)
        return false;
    Signature previous{};
    std::set<decltype(DealId::bytes)> seen;
    for (const auto &r : receipts) {
        if (r.previous != previous || r.holder != holder || !seen.insert(r.deal.bytes).second)
            return false;
        const auto bytes = message(r);
        auto ctx = context();
        if (EVP_DigestVerifyInit(ctx.get(), nullptr, nullptr, nullptr, &issuer) != 1)
            throw CryptoError("Ed25519 receipt verification initialization failed");
        const int status = EVP_DigestVerify(ctx.get(), r.signature.data(), r.signature.size(),
                                            bytes.data(), bytes.size());
        if (status < 0)
            throw CryptoError("Ed25519 receipt verification failed");
        if (status == 0)
            return false;
        previous = r.signature;
    }
    return true;
}

bool verify_chain(std::span<const Receipt> receipts, const HolderId &holder, EVP_PKEY &issuer,
                  const Signature &expected_head) {
    return !receipts.empty() && receipts.back().signature == expected_head &&
           verify_chain(receipts, holder, issuer);
}
} // namespace papr
