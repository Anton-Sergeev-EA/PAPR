# Local escrow simulation

The [API](../include/papr/deal.hpp) models an allocation in memory. It does
not check balances, lock assets, authenticate a party or issue transfers.
Use one [Deal](deal-states.md) per agreement. Serialize calls in chronological
order using the same local monotonic clock for every timestamp.

Call `bond(deal, Terms{price, collateral_per_party}, now)` before delivery.
The requester contributes the price plus one bond. The executor contributes
one equal bond. Both parameters must be positive and the whole pool must
fit in an unsigned 64-bit integer. There is no fixed bond ratio.
Only a committed deal before its deadline can lock terms. A failed call
leaves the original terms and state intact.

Call `settle(deal, now)` to obtain either an allocation or a reason for
returning none. For a price of 100 and a bond of 200 per party, the pool is 500.

| Condition | Result | Requester | Executor |
| --- | --- | ---: | ---: |
| No terms locked | unbonded | — | — |
| Waiting before deadline | awaiting_delivery | — | — |
| Verified on time, even if settled later | delivered | 200 | 300 |
| Unverified at or after deadline | refunded | 300 | 200 |
| Allocation already returned | already_settled | — | — |

A mismatch allows retry until the deadline. Timeout without a reveal also
permits a refund. This policy assigns no fault. It cannot resolve a dispute
about quality or prevent a requester from withholding evidence of delivery.
The penalty assumed in the [incentive model](equilibrium.md) is absent here.
Never use this simulation as payment authorization.

The caller must retain the first allocation. A second call cannot recover it.
A new process or another Deal instance does not share the settlement flag.
