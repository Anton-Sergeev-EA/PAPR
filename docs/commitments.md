# Result commitments v1

The application agrees on a unique 32-byte deal ID and retains an authenticated
commitment before accepting the result. Both parties must use the same ID and
exact result bytes. Empty results are allowed at this layer.

```cpp
#include <papr/papr.hpp>

bool matches(const papr::DealId& id, papr::Bytes original, papr::Bytes delivered) {
    const auto expected = papr::commit(id, original);
    return papr::reveal(id, expected, delivered);
}
```

The digest is SHA-256 over the concatenation of the ASCII bytes of
`PAPR/result/v1` (no terminator), the raw deal ID and the raw result.
The [public TLV record](wire-format.md) is exactly 34 bytes: tag 0x01, length 0x20, then
the 32 digest bytes. The deal ID travels separately. No trailing bytes
are accepted. This record is only a commitment, not a signed attestation.

A mismatch returns false. A backend failure throws `papr::CryptoError`.
Neither outcome by itself identifies a dishonest party. If an attacker
can replace both the commitment and the result, the check can succeed.
The digest is deterministic and may reveal guesses about predictable inputs.
Verification requires the complete payload and says nothing about quality,
execution, availability or payment.

See the [threat model](threat-model.md) for trust assumptions and residual risks.
