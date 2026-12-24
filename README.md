# PAPR — Peer-to-Peer Attestation of Proven Results

**English** · [Русский](README.ru.md) · [Deutsch](README.de.md) · [Español](README.es.md) · [Français](README.fr.md) · [Português](README.pt-BR.md) · [简体中文](README.zh-CN.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [العربية](README.ar.md) · [हिन्दी](README.hi.md)

PAPR is a proposed protocol for exchanging work and payment between two parties who do not trust each other. Its goal is to make cheating economically unattractive without requiring a third party to judge the work.

**C++20 prototype with local escrow simulation. No real payments.**

[`commit()` · `reveal()`](include/papr/papr.hpp) · [`bond()` · `settle()`](docs/escrow.md) · [`Receipt::issue()` · `verify_chain()`](docs/receipts.md) · CMake ≥ 3.20 · Ninja · OpenSSL 3 (libcrypto)

```sh
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
```

## How a deal would work

Suppose a requester pays an executor to render a video. Before work begins, they agree on the input, rendering parameters, acceptance checks, price, bonds and deadline.

1. **Proof of result.** The executor sends a commitment to the output and a compact proof. The requester checks the agreed property before downloading the full video.
2. **Two-phase escrow.** Both parties lock bonds in an external payment channel. After the executor reveals the video, the requester compares it with the commitment. The channel must be able to enforce the agreed outcome for a match, mismatch or timeout.
3. **Private receipts.** After an undisputed settlement, each party receives a signed receipt tied to the result hash. The design avoids a public reputation registry.

A matching hash shows that the executor delivered the bytes they committed to. It cannot establish that they rendered the requested scene. The specification must define what the proof checks and what a dishonest executor could still get away with.

## Proposed reference implementation

The plan is a standalone C++20 static library, `papr-core`, built with CMake and Ninja. Applications choose their own transport and payment channel. PAPR introduces no network, ledger or token of its own. An optional Python demo would use pybind11 to call the same C++ code.

| Proposed function | Responsibility |
| --- | --- |
| `bond()` | Check the agreed collateral and channel terms. |
| `commit()` | Bind a result to the deal and produce an attestation. |
| `open()` | Check the evidence included in the attestation. |
| `reveal()` | Compare the disclosed result with the commitment. |
| `settle()` | Determine the permitted settlement from the evidence and deadlines. |
| `verify_chain()` | Verify signatures and links between private receipts. |

## Open questions

[Local verification states and deadlines](docs/deal-states.md)

[When does a double bond deter cheating?](docs/equilibrium.md)

- **Incentives.** Under what assumptions would a bond twice the price deter cheating? The analysis must account for verification costs, the chance of detecting fraud and the cost of locking funds.
- **Enforcement.** What evidence can the payment channel evaluate if the parties disagree about delivery or one party goes silent?
- **Privacy.** How can someone prove a history of completed work without revealing counterparties or prices? How can a verifier detect transferred or fabricated histories?

## Author and contact

**Anton Sergeev** · [GitHub](https://github.com/Anton-Sergeev-EA) · [Apollonian](https://apollonian.ru/) · [avsergeev1981@gmail.com](mailto:avsergeev1981@gmail.com)

## License

[MIT License](LICENSE) © 2026 Anton Sergeev
