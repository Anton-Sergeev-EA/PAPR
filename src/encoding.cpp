#include "encoding.hpp"
#include "papr/receipt.hpp"
#include <algorithm>
namespace papr {

Commitment::Record Commitment::encode() const noexcept {
    Record record{detail::commitment_tag, detail::digest_length};
    std::copy(digest.begin(), digest.end(), record.begin() + 2);
    return record;
}

std::optional<Commitment> Commitment::decode(Bytes record) noexcept {
    // Reject trailing bytes so a second commitment cannot shadow the first.
    if (record.size() != Record{}.size() || record[0] != detail::commitment_tag ||
        record[1] != detail::digest_length)
        return std::nullopt;
    Commitment value;
    std::copy(record.begin() + 2, record.end(), value.digest.begin());
    return value;
}

namespace {
constexpr std::uint8_t receipt_tag = 0x02;
constexpr std::uint8_t receipt_length = 224;
static_assert(Receipt::Record{}.size() == 2 + receipt_length);
static_assert(DealId{}.bytes.size() + Commitment{}.digest.size() + HolderId{}.size() +
                  2 * Signature{}.size() ==
              receipt_length);
} // namespace

Receipt::Record Receipt::encode() const noexcept {
    Record record{receipt_tag, receipt_length};
    auto next = record.begin() + 2;
    for (Bytes field : {Bytes(deal.bytes), Bytes(result.digest), Bytes(holder), Bytes(previous),
                        Bytes(signature)})
        next = std::copy(field.begin(), field.end(), next);
    return record;
}

std::optional<Receipt> Receipt::decode(Bytes record) noexcept {
    if (record.size() != Record{}.size() || record[0] != receipt_tag || record[1] != receipt_length)
        return std::nullopt;
    Receipt receipt{};
    auto next = record.begin() + 2;
    const auto read = [&next](auto &field) {
        std::copy_n(next, field.size(), field.begin());
        next += field.size();
    };
    read(receipt.deal.bytes);
    read(receipt.result.digest);
    read(receipt.holder);
    read(receipt.previous);
    read(receipt.signature);
    return receipt;
}
} // namespace papr
