#include "encoding.hpp"
#include <algorithm>

namespace papr::detail {
constexpr std::uint8_t tag = 1;
constexpr std::uint8_t length = Commitment{}.digest.size();
static_assert(Record{}.size() == 2 + length);

Record encode(const Commitment &value) {
    Record record{tag, length};
    std::copy(value.digest.begin(), value.digest.end(), record.begin() + 2);
    return record;
}

std::optional<Commitment> decode(Bytes record) {
    // Reject trailing bytes so a second commitment cannot shadow the first.
    if (record.size() != Record{}.size() || record[0] != tag || record[1] != length)
        return std::nullopt;
    Commitment value;
    std::copy(record.begin() + 2, record.end(), value.digest.begin());
    return value;
}
} // namespace papr::detail
