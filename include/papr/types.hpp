#pragma once
#include <array>
#include <cstdint>
#include <optional>
#include <span>

namespace papr {
using Bytes = std::span<const std::uint8_t>;
struct DealId {
    std::array<std::uint8_t, 32> bytes{};
};
struct Commitment {
    using Record = std::array<std::uint8_t, 34>;
    [[nodiscard]] Record encode() const noexcept;
    // Structural validation only. Authenticate the record separately.
    [[nodiscard]] static std::optional<Commitment> decode(Bytes record) noexcept;
    std::array<std::uint8_t, 32> digest{};
    bool operator==(const Commitment &) const = default;
};
} // namespace papr
