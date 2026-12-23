# Local verification states

Create one [Deal](../include/papr/deal.hpp) per unique deal ID after authenticating
the [commitment](commitments.md). Construction copies the ID, commitment and
deadline. The application owns the object and serializes all access.

```cpp
#include <papr/papr.hpp>

papr::RevealStatus receive(papr::Deal& active, papr::Bytes complete_payload) {
    return papr::reveal(active, complete_payload, std::chrono::steady_clock::now());
}
```

Use a local monotonic clock for both deadline and complete arrival time.
Never accept a peer's timestamp. The cutoff is exclusive. State changes
on reveal or when [settlement](escrow.md) expires a bonded deal. Reading state alone does not trigger expiration.

| Current state | Event | Return value | Next state |
| --- | --- | --- | --- |
| committed | Arrival at or after deadline | expired | expired |
| committed | On time, digest differs | mismatch | committed |
| committed | On time, digest matches | accepted | verified |
| committed | On time, backend fails | throws CryptoError | committed |
| verified | Any subsequent delivery | already_verified | verified |
| expired | Any subsequent delivery | expired | expired |

Only accepted signals a newly verified payload. Terminal states skip hashing,
so already_verified says nothing about the new bytes. Limit retries and sizes
outside this library. Expiration is a local observation, never proof of fault.

The stateless overload still checks bytes on every call. Creating another
Deal or restarting the process loses replay protection. A settlement system
would need a durable record keyed by deal ID and atomic enforcement of a
single outcome across processes. No transition moves funds or attests quality.
See the [threat model](threat-model.md).
