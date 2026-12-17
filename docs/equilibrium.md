# Does a bond twice the price deter cheating?

**Only under specific assumptions.** A bond can deter a detectable violation.
It cannot make an unobservable quality requirement enforceable.

## One funded deal

Two risk-neutral parties each lock a bond B until settlement, at most T.
The requester also funds the price P > 0. Hold the requester's verification
policy fixed. An honest executor spends C, receives P and recovers B.
Honest work is never rejected. A shortcut saves S in work costs.
If it succeeds, settlement is identical to honest delivery. If caught
and penalized, the executor loses B and receives no payment.

Let q be the probability that the shortcut actually triggers this penalty
before the deadline. This includes the chance of a check, detection,
availability of admissible evidence and enforcement. A local warning alone
does nothing. Let D be the shortcut's extra expected costs relative to honest
work, including any difference in funding costs. D may be negative.

## Executor incentive constraint

1. Honest profit is `P - C - K`, where K is the honest cost of locking funds.
2. Shortcut profit is `(1 - q)P - qB - (C - S) - K - D`.
3. Subtracting gives the expected gain `S - D - q(P + B)`.
4. Honesty strictly beats this shortcut exactly when `q(P + B) > S - D`.
5. With `B = 2P`, this requires `q > (S - D)/(3P)`. Equality gives indifference.

If every shortcut saves at most P, has D ≥ 0 and faces q > 1/3,
a double bond suffices against those shortcuts. This is a best response
to a fixed policy. It does not establish a unique two-party equilibrium.

## Counterexamples

Take P = 100, B = 200, C = S = 60 and D = 0. All amounts use the same unit.

| Probability of enforced penalty | Gain over honest work | Executor preference |
| --- | ---: | --- |
| 0% | +60 | Shortcut |
| 10% | +30 | Shortcut |
| 20% | 0 | Indifferent |
| 25% | −15 | Honest work |

An executor can commit to a blank video and deliver those exact bytes.
If the only check compares hashes, q = 0 for this shortcut. Increasing
the bond cannot help. The agreement needs a check for the requested scene
and a settlement rule that can act on its failure.

## Requester incentives and participation

Suppose checking costs V > 0 and skipping it has no penalty. If the requester
expects honest delivery with certainty and checking offers no other benefit,
skipping saves V. If enforcement requires that check, skipping makes q zero.
Even a tiny V breaks the proposed equilibrium of always checking and always
delivering honestly in this game.

If silence after delivery produces the same payout at T as prompt acceptance
and waiting is free, the requester is indifferent. A timeout alone cannot
make prompt acceptance strictly preferable.

Before funding, an executor with a zero outside option needs `P - C - K ≥ 0`.
A requester valuing the result at W and paying funding cost R needs
`W - P - V - R ≥ 0` for verified honest delivery. Both must have the funds
to lock. Larger bonds or longer deadlines can exclude honest participants.

## Requirements for the threat model

For each deviation, identify who checks, what evidence the channel accepts,
which funds can be lost and when. Include false complaints, withheld results
and unavailable channels. If the channel can seize only B while the executor
keeps P, the expected loss falls to `qB`. Recalculate the threshold before
claiming deterrence. No payment mechanism is assumed to exist in PAPR yet.
