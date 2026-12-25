# PAPR binary records v1

## Commitment record v1

Applications exchange exactly one 34-byte record per commitment. The transport
supplies framing. Agree on version 1 and the 32-byte deal ID separately.
The [digest calculation](commitments.md) binds that ID to the result.

| Byte offset | Size in bytes | Value |
| --- | ---: | --- |
| 0 | 1 | Type 0x01 |
| 1 | 1 | Length 0x20, counting only the digest |
| 2–33 | 32 | Raw SHA-256 bytes in output order |

The public header is `<papr/papr.hpp>`. Both operations are non-throwing.

- `Commitment::encode() const` returns a fixed-size `Commitment::Record` by value.
- `Commitment::decode(Bytes)` returns an owning `std::optional<Commitment>`.
  Any other header, truncation or trailing byte produces `std::nullopt`.
  The input buffer can be reused immediately.

Any 32 bytes form a syntactically valid digest. Authenticate the record and
deal context before constructing a [Deal](deal-states.md). A successful parse
does not identify the sender or verify delivery.

### Interoperability vector

Hexadecimal below is for display only. Send binary bytes without a terminator.

```text
deal    000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f
result  00ff01
record  0120d9c104dff780d91cc71359fb13a2a253dcc8e5f5c4077e2ecc3f2c721012c983
```

Run `ctest --test-dir build -R '^wire[.]' --output-on-failure` after building.

## Delivery receipt record v1

Use `Receipt::encode()` to produce one 226-byte record and
`Receipt::decode(Bytes)` to obtain an owning optional receipt. The decoder
requires an exact header and size. Truncation, trailing bytes and unknown
types or lengths return `std::nullopt`. Frame each receipt separately.

| Offset | Size in bytes | Value |
| ---: | ---: | --- |
| 0 | 1 | Type 0x02 |
| 1 | 1 | Length 0xe0 (224) |
| 2 | 32 | Deal ID |
| 34 | 32 | Commitment digest without its TLV header |
| 66 | 32 | Holder ID |
| 98 | 64 | Previous signature or 64 zero bytes for the first record |
| 162 | 64 | Ed25519 signature |

The [signed message](receipts.md) uses the domain prefix followed by bytes
2 through 161 inclusive. Neither the header nor the current signature is
part of that message. Decode first, then call `verify_chain` with the expected
holder and trusted issuer key. A structurally valid record can be forged.

For a layout-only vector, append bytes 0x00 through 0xdf in ascending order
to the header 0x02 0xe0. This exercises field offsets without a valid signature.
Run `ctest --test-dir build -R '^receipt[.]' --output-on-failure` for the
layout, malformed inputs and signed two-deal round trip.
