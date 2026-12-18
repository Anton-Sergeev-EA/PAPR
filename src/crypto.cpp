#include "crypto.hpp"
#include "papr/error.hpp"
#include <memory>
#include <openssl/evp.h>
#include <string_view>

namespace papr::detail {
Commitment hash_result(const DealId &deal, Bytes result) {
    // The fixed-width deal ID separates the domain from arbitrary binary payloads.
    constexpr std::string_view domain = "PAPR/result/v1";
    std::unique_ptr<EVP_MD_CTX, decltype(&EVP_MD_CTX_free)> ctx(EVP_MD_CTX_new(), EVP_MD_CTX_free);
    Commitment output;
    unsigned int size = 0;
    if (!ctx || EVP_DigestInit_ex(ctx.get(), EVP_sha256(), nullptr) != 1 ||
        EVP_DigestUpdate(ctx.get(), domain.data(), domain.size()) != 1 ||
        EVP_DigestUpdate(ctx.get(), deal.bytes.data(), deal.bytes.size()) != 1 ||
        (!result.empty() && EVP_DigestUpdate(ctx.get(), result.data(), result.size()) != 1) ||
        EVP_DigestFinal_ex(ctx.get(), output.digest.data(), &size) != 1 ||
        size != output.digest.size()) {
        throw CryptoError("PAPR result digest failed");
    }
    return output;
}
} // namespace papr::detail
