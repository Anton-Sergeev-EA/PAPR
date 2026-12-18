#pragma once
#include "papr/types.hpp"
#include <optional>

namespace papr::detail {
using Record = std::array<std::uint8_t, 34>;
Record encode(const Commitment &value);
std::optional<Commitment> decode(Bytes record);
} // namespace papr::detail
