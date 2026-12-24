#include "papr/papr.hpp"
#include <memory>
#include <openssl/evp.h>
#include <string_view>

namespace {
using namespace papr;
using Key = std::unique_ptr<EVP_PKEY, decltype(&EVP_PKEY_free)>;
Key generate() { return Key(EVP_PKEY_Q_keygen(nullptr, nullptr, "ED25519"), EVP_PKEY_free); }
bool check(std::string_view test) {
    auto key = generate();
    if (!key)
        return false;
    std::array<unsigned char, 32> raw{};
    auto size = raw.size();
    if (EVP_PKEY_get_raw_public_key(key.get(), raw.data(), &size) != 1 || size != raw.size())
        return false;
    Key pub(EVP_PKEY_new_raw_public_key_ex(nullptr, "ED25519", nullptr, raw.data(), size),
            EVP_PKEY_free);
    if (!pub)
        return false;
    constexpr HolderId holder{7};
    constexpr Deal::Time now{};
    constexpr auto end = Deal::Time::max();
    constexpr std::array<std::uint8_t, 2> data{42, 0};
    Deal a({{1}}, commit({{1}}, data), end);
    Deal b({{2}}, commit({{2}}, data), end);
    if (bond(a, {10, 20}, now) != BondStatus::locked)
        return false;
    if (test == "refund")
        return std::holds_alternative<Allocation>(settle(a, end)) &&
               !Receipt::issue(a, holder, *key);
    if (reveal(a, data, now) != RevealStatus::accepted)
        return false;
    if (test == "lifecycle")
        return !Receipt::issue(a, holder, *key);
    if (!std::holds_alternative<Allocation>(settle(a, now)) ||
        bond(b, {10, 20}, now) != BondStatus::locked ||
        reveal(b, data, now) != RevealStatus::accepted ||
        !std::holds_alternative<Allocation>(settle(b, now)))
        return false;
    auto first = Receipt::issue(a, holder, *key).value();
    auto second =
        Receipt::issue(test == "duplicate" ? a : b, holder, *key, first.signature).value();
    std::array chain{first, second};
    if (test == "valid")
        return verify_chain(chain, holder, *pub);
    if (test == "empty")
        return !verify_chain({}, holder, *pub);
    if (test == "holder")
        return !verify_chain(chain, HolderId{8}, *pub);
    if (test == "issuer") {
        auto other = generate();
        return other && !verify_chain(chain, holder, *other);
    }
    if (test == "signature")
        chain[1].signature.back() ^= 1;
    else if (test == "result")
        chain[1].result.digest.front() ^= 1;
    else if (test == "deal")
        chain[1].deal.bytes.front() ^= 8;
    else if (test == "order")
        std::swap(chain[0], chain[1]);
    else if (test != "duplicate")
        return false;
    return !verify_chain(chain, holder, *pub);
}
} // namespace
int main(int argc, char **argv) { return argc == 2 && check(argv[1]) ? 0 : 1; }
