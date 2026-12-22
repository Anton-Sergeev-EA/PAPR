# Commitment record v1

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

## Interoperability vector

Hexadecimal below is for display only. Send binary bytes without a terminator.

```text
deal    000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f
result  00ff01
record  0120d9c104dff780d91cc71359fb13a2a253dcc8e5f5c4077e2ecc3f2c721012c983
```

Run `ctest --test-dir build -R '^wire[.]' --output-on-failure` after building.
