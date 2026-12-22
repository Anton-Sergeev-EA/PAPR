#include "papr/papr.hpp"
#include <numeric>
#include <string_view>

namespace {
bool check(std::string_view name) {
    using papr::Commitment;
    papr::DealId id;
    std::iota(id.bytes.begin(), id.bytes.end(), 0);
    constexpr std::array<std::uint8_t, 3> payload{0, 255, 1};
    Commitment::Record record{0x01, 0x20, 0xd9, 0xc1, 0x04, 0xdf, 0xf7, 0x80, 0xd9,
                              0x1c, 0xc7, 0x13, 0x59, 0xfb, 0x13, 0xa2, 0xa2, 0x53,
                              0xdc, 0xc8, 0xe5, 0xf5, 0xc4, 0x07, 0x7e, 0x2e, 0xcc,
                              0x3f, 0x2c, 0x72, 0x10, 0x12, 0xc9, 0x83};
    if (name == "vector") {
        const auto expected = papr::commit(id, payload);
        return expected.encode() == record && Commitment::decode(record) == expected;
    }
    if (name == "headers") {
        for (unsigned header = 0; header < 65536; ++header) {
            record[0] = static_cast<std::uint8_t>(header >> 8);
            record[1] = static_cast<std::uint8_t>(header);
            if (Commitment::decode(record).has_value() != (header == 0x0120))
                return false;
        }
        return true;
    }
    if (name == "tamper") {
        for (std::size_t i = 2; i < record.size(); ++i) {
            record[i] ^= 1;
            const auto changed = Commitment::decode(record);
            if (!changed || papr::reveal(id, *changed, payload))
                return false;
            record[i] ^= 1;
        }
        return true;
    }
    if (name == "delivery") {
        const auto received = Commitment::decode(record);
        record.fill(0);
        if (!received)
            return false;
        papr::Deal deal(id, *received, papr::Deal::Time::max());
        return papr::reveal(deal, payload, papr::Deal::Time{}) == papr::RevealStatus::accepted;
    }
    return false;
}
} // namespace
int main(int argc, char **argv) { return argc == 2 && check(argv[1]) ? 0 : 1; }
