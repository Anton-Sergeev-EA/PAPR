#pragma once
#include <array>
#include <cstdint>
#include <span>

namespace papr {
using Bytes = std::span<const std::uint8_t>;
struct DealId {
    std::array<std::uint8_t, 32> bytes{};
};
struct Commitment {
    std::array<std::uint8_t, 32> digest{};
    bool operator==(const Commitment &) const = default;
};
} // namespace papr
