#include "encoding.hpp"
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
} // namespace papr
