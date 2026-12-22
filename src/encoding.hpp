#pragma once
#include "papr/types.hpp"

namespace papr::detail {
inline constexpr std::uint8_t commitment_tag = 0x01;
inline constexpr std::uint8_t digest_length = 0x20;
static_assert(Commitment{}.digest.size() == digest_length);
static_assert(Commitment::Record{}.size() == 2 + digest_length);
} // namespace papr::detail
