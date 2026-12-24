# Threat model for result commitments

## Trust boundary

The [current API](../include/papr/papr.hpp) compares a complete byte sequence
with a [commitment](commitments.md) under a caller-supplied deal ID. The caller
must establish the agreed terms, authenticate the commitment before delivery
and retain both the ID and commitment locally. Assume an intact verifier,
trusted local storage and a working SHA-256 implementation.

Either participant may lie or stop responding. An intermediary may read,
replace, reorder or drop messages. For receipts, consider collusion too.
The assets are result integrity, confidentiality, access to funds and control
over claims of prior work. Only the first has a check in this build.

## Threats and required controls

| Actor and capability | Failure | Current behavior | Required control or residual risk |
| --- | --- | --- | --- |
| Executor changes delivered bytes | Substitution after commitment | A mismatch returns false | Retain the authenticated original. A mismatch alone cannot identify who changed the bytes. |
| Executor chooses the initial result | A blank video matches its own digest | Verification succeeds | Agree on independent acceptance checks. Subjective quality remains outside automated settlement. |
| Intermediary replaces both messages | A different result and commitment agree | Verification succeeds against the replacement | Authenticate the deal, terms, sender and original commitment together before accepting delivery. |
| Intermediary replays a message | Duplicate completion | A changed ID fails against the old digest. Same-deal repeats succeed. | Use unique agreed IDs and persist one terminal outcome per deal across retries and restarts. |
| Intermediary supplies malformed records or excessive payloads | Ambiguity or resource exhaustion | TLV parsing rejects malformed records. Hashing reads the whole payload. | Enforce negotiated size and time limits before buffering input. |
| Observer knows likely outputs | Predictable content may be identifiable | Commitments are deterministic | Treat commitments as sensitive. Protect transport and storage. Metadata may still leak. |
| Executor withholds delivery | Requester cannot verify anything | No delivery evidence | Require channel-verifiable delivery evidence before any timeout payout. Silence alone proves nothing. |
| Requester disputes a valid result or goes silent | Wrongful forfeiture or stalled payout | Local verdicts cannot transfer funds | Require independently checkable evidence and a defined dispute window. Never penalize on a complaint alone. |
| Third party delays channel access | Honest evidence arrives too late | No channel or clock is implemented | Specify finality, clock assumptions and an outage policy before funding. A partition can defeat deadlines. |
| Counterparties collude or a thief copies a receipt | Invented or borrowed reputation | Single-issuer [signature checks](receipts.md) cannot detect copying or collusion | Bind receipts to a result and require proof of holder control. Collusion and transferred keys remain unresolved. |

## Economic limits

In the [incentive model](equilibrium.md), detection only matters if the
penalty can be enforced. A blank but correctly committed video has zero
probability of detection by byte comparison alone. No bond changes that.
This prototype has no enforcement path for any violation.

Locking collateral also excludes participants with insufficient liquidity.
A discounted assignment of a channel claim to a third party is an open
question. It would introduce a counterparty and require separate analysis
of consent, privacy and double assignment. It is outside this design.

## Regression checks

Run CTest with the filter `-R '^proof[.]'`. The changed, truncated and deal
cases exercise rejection. The replacement and replay cases deliberately
expect a successful comparison when the caller trusts a replacement or
repeats a valid input. These outcomes explain why a successful comparison
must never authorize a payout on its own. A backend error is inconclusive.

## Stateful verification

The replacement and replay observations above describe the stateless API.
The [local verification state machine](deal-states.md) pins the initial
commitment and accepts only one matching delivery per instance. It cannot
authenticate the initial input or coordinate multiple instances.
