# Signed delivery receipts v1

A receipt records one issuer's acknowledgement of a locally verified and
settled delivery. It omits prices, collateral and names. It is signed, not
encrypted. Keep it off public logs. Stable identifiers can link transactions.

## Calling the API

Include [papr/papr.hpp](../include/papr/papr.hpp). The caller owns the OpenSSL
keys. Use an Ed25519 private key to issue and an independently authenticated
Ed25519 public key to verify. The library does not persist either.

1. Complete a [local settlement](escrow.md). Check the intended recipient
   and the history you wish to extend before authorizing a signature.
2. Call `Receipt::issue(deal, holder, issuer)` for the first receipt. Pass
   the previous receipt's signature as the fourth argument thereafter.
   The method returns an empty optional for unsettled or refunded deals.
3. Call `verify_chain(receipts, holder, issuer)` in oldest-first order.
   Pin the expected holder ID and issuer key outside the received data.
   The chain must be nonempty with unique deal IDs and valid links.
   Backend errors may throw CryptoError. Treat exceptions as inconclusive.

## Signed bytes

Use Ed25519 directly over these concatenated fields without a terminator,
padding, hex conversion or an additional application hash.

| Offset | Bytes | Field |
| ---: | ---: | --- |
| 0 | 17 | ASCII `PAPR/delivered/v1` |
| 17 | 32 | Deal ID |
| 49 | 32 | Raw result commitment digest without TLV header |
| 81 | 32 | Holder ID chosen by the application |
| 113 | 64 | Previous signature, all zeros for the first receipt |

The detached signature is 64 bytes. Use the [binary receipt format](wire-format.md) for storage or transport.

## Checking a known history

Use `verify_chain(receipts, holder, issuer, expected_head)` when the application
has independently retained the final 64-byte signature for this issuer and
holder. The chain must be nonempty, end at that exact signature and pass
all checks of the three-argument form. Never take the expected signature
from the history currently being checked.

For example, after accepting A → B, save B's signature in trusted storage.
A alone and a separately signed A → C can both pass the three-argument
check. Neither passes with B as the expected head. A → B → C also fails
that exact check. To accept an extension, verify the full new history and
confirm that B's signature is at the previously recorded position before
updating the stored length and signature together.

The library does not persist checkpoints or discover newer receipts.
Restoring an old checkpoint can make an old history appear current.

## Limits

A valid chain covers one issuer and one holder. A copied chain can still verify.
The holder ID does not prove control of a key. Issuance can be repeated and
does not validate the preceding history. Forks and valid prefixes are possible.
Limit the number of records before verification.

The issuer can create a local deal without doing real work. Signatures alone
cannot establish payment, quality, independent counterparties or honest conduct.
