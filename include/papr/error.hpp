#pragma once
#include <stdexcept>
namespace papr {
struct CryptoError : std::runtime_error {
    using std::runtime_error::runtime_error;
};
} // namespace papr
