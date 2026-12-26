#include "papr/papr.hpp"
#include <memory>
#include <numeric>
#include <openssl/evp.h>
#include <string_view>
#include <vector>

namespace {
using namespace papr;
using Key = std::unique_ptr<EVP_PKEY, decltype(&EVP_PKEY_free)>;
Key generate() { return Key(EVP_PKEY_Q_keygen(nullptr, nullptr, "ED25519"), EVP_PKEY_free); }
bool check(std::string_view test) {
    if (test == "layout") {
        Receipt::Record record{2, 224};
        std::iota(record.begin() + 2, record.end(), 0);
        auto r = Receipt::decode(record);
        return r && r->deal.bytes.front() == 0 && r->result.digest.front() == 32 &&
               r->holder.front() == 64 && r->previous.front() == 96 &&
               r->signature.front() == 160 && r->signature.back() == 223 && r->encode() == record;
    }
    if (test == "malformed") {
        Receipt::Record record{2, 224};
        for (std::size_t n = 0; n < record.size(); ++n)
            if (Receipt::decode(Bytes(record).first(n)))
                return false;
        std::vector<std::uint8_t> extra(record.begin(), record.end());
        extra.push_back(0);
        if (Receipt::decode(extra))
            return false;
        record[0] = 1;
        if (Receipt::decode(record))
            return false;
        record[0] = 2;
        record[1] = 223;
        return !Receipt::decode(record);
    }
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
    auto wire = commit({{1}}, data).encode();
    auto expected = Commitment::decode(wire);
    if (!expected)
        return false;
    Deal a({{1}}, *expected, end);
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
    if (test == "pinned")
        return verify_chain(chain, holder, *pub, second.signature);
    if (test == "prefix") {
        const auto prefix = std::span(chain).first(1);
        return verify_chain(prefix, holder, *pub) &&
               !verify_chain(prefix, holder, *pub, second.signature);
    }
    if (test == "stale_head")
        return !verify_chain(chain, holder, *pub, first.signature);
    if (test == "pinned_empty")
        return !verify_chain({}, holder, *pub, Signature{});
    if (test == "pinned_modified") {
        chain.front().result.digest[0] ^= 1;
        return !verify_chain(chain, holder, *pub, second.signature);
    }
    if (test == "fork") {
        const DealId alternate{{3}};
        Deal c(alternate, commit(alternate, data), end);
        if (bond(c, {10, 20}, now) != BondStatus::locked ||
            reveal(c, data, now) != RevealStatus::accepted ||
            !std::holds_alternative<Allocation>(settle(c, now)))
            return false;
        chain.back() = Receipt::issue(c, holder, *key, first.signature).value();
        return verify_chain(chain, holder, *pub) &&
               !verify_chain(chain, holder, *pub, second.signature);
    }
    if (test == "transport" || test == "altered") {
        auto left = chain[0].encode();
        auto right = chain[1].encode();
        if (test == "altered")
            right[34] ^= 1;
        auto a_record = Receipt::decode(left);
        auto b_record = Receipt::decode(right);
        if (!a_record || !b_record)
            return false;
        left.fill(0);
        right.fill(0);
        const std::array received{*a_record, *b_record};
        return verify_chain(received, holder, *pub) == (test == "transport");
    }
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
