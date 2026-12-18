#include "../src/encoding.hpp"
#include "papr/papr.hpp"
#include <numeric>
#include <string_view>
#include <vector>

namespace {
bool check(std::string_view name) {
    papr::DealId deal;
    std::iota(deal.bytes.begin(), deal.bytes.end(), 0);
    std::array<std::uint8_t, 3> data{0, 255, 1};
    auto value = papr::commit(deal, data);
    if (name == "vector") {
        // Independent SHA-256 vector for the domain, deal 00..1f and payload 00ff01.
        constexpr papr::Commitment expected{{0xd9, 0xc1, 0x04, 0xdf, 0xf7, 0x80, 0xd9, 0x1c,
                                             0xc7, 0x13, 0x59, 0xfb, 0x13, 0xa2, 0xa2, 0x53,
                                             0xdc, 0xc8, 0xe5, 0xf5, 0xc4, 0x07, 0x7e, 0x2e,
                                             0xcc, 0x3f, 0x2c, 0x72, 0x10, 0x12, 0xc9, 0x83}};
        return value == expected && papr::reveal(deal, expected, data);
    }
    if (name == "replacement") {
        data[0] ^= 1;
        const auto replacement = papr::commit(deal, data);
        return !papr::reveal(deal, value, data) && papr::reveal(deal, replacement, data);
    }
    if (name == "replay") {
        // A stateless comparison cannot consume a deal or prevent duplicate settlement.
        return papr::reveal(deal, value, data) && papr::reveal(deal, value, data);
    }
    if (name == "changed") {
        data[1] ^= 1;
        return !papr::reveal(deal, value, data);
    }
    if (name == "truncated")
        return !papr::reveal(deal, value, papr::Bytes(data).first(2));
    if (name == "deal") {
        deal.bytes.back() ^= 1;
        return !papr::reveal(deal, value, data);
    }
    if (name == "empty")
        return papr::reveal(deal, papr::commit(deal, {}), {}) && !papr::reveal(deal, value, {});
    auto record = papr::detail::encode(value);
    if (name == "encoding")
        return record[0] == 1 && record[1] == 32 && papr::detail::decode(record) == value;
    if (name == "malformed") {
        using papr::detail::decode;
        for (std::size_t n = 0; n < record.size(); ++n)
            if (decode(papr::Bytes(record).first(n)))
                return false;
        std::vector<std::uint8_t> extra(record.begin(), record.end());
        extra.push_back(0);
        if (decode(extra))
            return false;
        record[0] = 2;
        if (decode(record))
            return false;
        record[0] = 1;
        record[1] = 31;
        return !decode(record);
    }
    return false;
}
} // namespace
int main(int argc, char **argv) { return argc == 2 && check(argv[1]) ? 0 : 1; }
