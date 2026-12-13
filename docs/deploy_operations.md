# Deploy and air patrol

The [function records](functions/deploy_operations.tsv) cover 24 directly
tested Linux XP2 addresses. The unit lookup also appears in discovery, leaving
23 new addresses. The existing [air placement](functions/rebase.tsv) remains
partial.

## Orders and placement

Register `deploy_operations::Deploy` after Coastal Raid and before ReBase.
Its world borrows the [teleport and rebase world](teleport_operations.md),
diplomatic relations and the same grants roster, map and parent links used for
unit placement. Populate feature movement rows by feature index in definition
order. The unit context supplies owner visibility. Bind the rebase manager's
child and air placement callbacks to the movement services. Set
`Rebase::roster` to the owner's grant player to synchronize the stored layer
and formation location before placement reports.

* Deploy requires air domain 1 and excludes `PROMOTION_CLASS_AIR_BOMBER`.
  The visibility-only check ends there. The full check uses maximum movement
  even when the unit has spent all its moves. A visible destination must be
  within that radius of both the current unit and its paired base. The optional
  plot given to the handler does not override the aircraft's location.
* Bases can be a district, carrier or improvement plot. A district or carrier
  lookup uses the unit owner's roster and the low 16 bits of the parent ID.
  The improvement parent supplies a plot index. Deploy does not recheck base
  capacity, completion or damage.
* A tile must be passable and unowned, owned or allied. The first feature
  movement row must allow passage and destination. Other rows have no effect.
  A foreign unit on the aircraft's layer blocks deployment. A friendly unit
  blocks only if it is a different unit with the same formation class.
* With no target, pass `unit_operations::Results*` to CanStart. A nonempty list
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
locations in direction order. Candidates must be living aircraft on intercept.
Owner filtering, war, visibility, movement and combat restrictions depend on
the supplied players and flags. Flags `1`, `4`, `8` and `0x40` respectively
require war, require movement without cargo, allow noncombat units and request
visibility. The excluded defender still participates in strength comparisons.

Supply the live placement view with resolved unit combat and a defense
modifier callback. The native comparison requests air type `0x46a0d8c5`,
a null plot, null combat results and member 1. It compares signed Q8 totals
strictly, keeping the first candidate on ties or without an attacker.
Attaching the selected member to combat results and resolving air combat
remain separate work.

## Evidence and limits

The supplied c6-re archive `artifacts/linux-operation-registry/native-1.json`
(SHA-256 `d8a43667523e9385bfa9ac35594027609b26d7755551c0bab46d226917899901`)
records slot 6 of 63, hash `0x14153aa4`, vtable address point `0x3afe870`
and parameter factory `0x2d9c140`. The registry test uses synthetic hashes for
the other rows. Native branches and registration order at `0x2d77def` come
from the pinned Linux XP2 library at SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.

Gameplay checks use synthetic inputs. No live comparison was run. No direct
RNG draws appeared in the traced handlers, and the deployment and return
tests check the gameplay call count. The native code expects valid pointers.
Missing promotion classes, off-map target lookups and stale unresolved
occupants fail admission here. A missing Start payload for a live unit and
negative search radii throw. Placement covers on-map aircraft with stable
visibility and embarkation. Movement validation, entry effects, reporting,
sight and air defense modifiers need the corresponding live bindings.
