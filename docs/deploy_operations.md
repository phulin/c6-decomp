# Deploy and air patrol

The [function records](functions/deploy_operations.tsv) cover 24 directly
tested Linux XP2 addresses. The unit lookup also appears in discovery, leaving
23 new addresses. [Air placement](functions/rebase.tsv) uses the shared unit routine.

## Orders and placement

* Deploy requires air domain 1 and excludes `PROMOTION_CLASS_AIR_BOMBER`. A visible destination must be
  within that radius of both the current unit and its paired base. The optional
  plot given to the handler does not override the aircraft's location.
* Bases can be a district, carrier or improvement plot. A district or carrier
  lookup uses the unit owner's roster and the low 16 bits of the parent ID. Deploy does not recheck base
  capacity, completion or damage.
* A tile must be passable and unowned, owned or allied. The first feature
  movement row must allow passage and destination. Other rows have no effect.
  A foreign unit on the aircraft's layer blocks deployment. A friendly unit
  blocks only if it is a different unit with the same formation class.
* A nonempty list
  replaces the array at `0x7341ab55` in center and ring order. Explicit
  coordinates and empty results leave the array alone.
* Start reports the operation, sets interception, calls formation Move To with
  the shared modifiers ORed with `0x800`, and finishes moves. This includes
  rejected movement and the current plot. Deployment keeps the base pairing.
  Start sets removal even for a null actor and preserves the action flag.

The queue test deploys an aircraft, finds it on patrol from the next hex,
restores movement, then returns it to its full parent through ReBase. It checks
the patrol healing exception and the loss of interception after returning.

## Patrol lookup

`Patrol::GetBestInterceptor` uses the attacker's layer or layer zero. A match
on the center plot ends the search there. Otherwise it scans all six adjacent
locations in direction order. Candidates must be living aircraft on intercept. Flags `1`, `4`, `8` and `0x40` respectively
require war, require movement without cargo, allow noncombat units and request
visibility. The excluded defender still participates in strength comparisons.

The native comparison requests air type `0x46a0d8c5`,
a null plot, null combat results and member 1. It compares signed Q8 totals
strictly, keeping the first candidate on ties or without an attacker.
Attaching the selected member to combat results and resolving air combat
remain separate work.

## Evidence

The supplied c6-re archive `artifacts/linux-operation-registry/native-1.json`
(SHA-256 `d8a43667523e9385bfa9ac35594027609b26d7755551c0bab46d226917899901`)
records slot 6 of 63, hash `0x14153aa4`, vtable address point `0x3afe870`
and parameter factory `0x2d9c140`. Native branches and registration order at `0x2d77def` come
from the pinned Linux XP2 library at SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
