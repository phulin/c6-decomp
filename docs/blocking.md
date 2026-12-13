# End-turn decisions

`NotificationManager` owns 64 ordered player lists and per-player unsigned
next IDs. For `TurnEffects::EndTurnBlockingState`, call
`manager.UpdateEndTurnBlockingState(processor.players[id].blocking_state, refresh, decisions, update, effects)`
and return the result. The scheduler still owns first-update invalidation.
The manager reads the blocker even on a completed turn. Refresh runs an
update between two reads. A changed value is stored before reporting the
old and new values for the local player. These decisions do not change the
scheduler's readiness predicate or reject a turn-completion message.

Supply one player's current `PlayerDecisions` per call, including the
complete city and unit ranges and evaluated phase, research and unit
predicates. `human` is the player instance query. `configured_human` is the
distinct configuration check for automatic notifications. Supply the
supported auto-notify definitions in iteration order. Add a targeted
production decision separately by setting its target, applying
`InitializeDecision`, checking `IsRedundant` and calling `Add`. A targetless
production decision normally expires immediately. Input spans and query
results must remain valid and stable for the call. Event hooks see changes
in order. They must not reenter the manager or erase records. Cleanup
invalidates pointers to removed records. There is no rollback on exceptions.

For Consider Raze, supply `CityDecision::just_conquered_from` from the
live activation record for every owned city. The notification stays
pending until the last marker clears or the city leaves the roster.
Its blocker requires tactical permission. [Delivering the city command](city_transfer.md)
separately requires strategic permission.

For Fill Civic Slot, bind `PlayerDecisions::policies` to the owner's live
`PolicyDecision` for as long as the notification can be queried. Missing
bindings throw on expiry checks. Include the automatic definition when
using stock rules. The manager checks the current [slots and unlocks](policies.md)
each time it evaluates the notification. Anarchy, a missing required city
or insufficient unlocked cards for the entire government expires it.
Ordinarily any opening is enough to keep it pending. When the rules allow
empty slots, the notification requires every slot to be open. This equality
also holds for zero slots.

## Evidence

Linux XP2 Steam build 15296837, SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
The RVAs below refer to the local ELF instructions and relocations. The
manager and instance vtable address points are `0x3af6300` and `0x3af6238`.

| RVAs | Observed behavior |
| --- | --- |
| `0x2b5bd70`, `0x2b5be10` | Read, optionally update and read again, then set and conditionally send the local change event. |
| `0x2d2ee00`, `0x2d30840`, `0x2d2f330–0x2d2f350`, `0x2d2f430–0x2d2f480` | Initialize 64 owners. Only the find and has wrappers here short-circuit player −1. |
| `0x2d31060`, `0x2d30d80`, `0x2d30e20`, `0x2d30fd0`, `0x2d2e3b0`, `0x2cd05c0` | Check phase before querying a blocker. Keep the first nonzero entry at the greatest unsigned severity. Requery the winner. Exact searches ignore phase and include zero matches. Dismissed and expired entries return zero. |
| `0x2d29200`, `0x2d2e250–0x2d2e2d0`, `0x2006720` | Base phase validity, signed inclusive deadline with 32-bit addition, needed and duplicate checks. The candidate's boolean parameter `0x42fc7f19` bypasses duplicates. Compare both optional integers at `0x55c7a3f8`, location, target and type. |
| `0x2d297a0–0x2d29870`, `0x2d29980–0x2d29a40`, `0x2d2a2d0–0x2d2a3a0` | Production checks the owner's target city, delayed death and queue. Civic and tech require cities and remaining options. A selected legal choice expires the notification. Only tech checks human control. All three use strategic phase eligibility. |
| `0x27a9f20`, `0x2b5c0d0`, `0x2d2a9c0–0x2d2aae0` | Accumulate four unit counters. Human command notifications retain the movable count minus exclusions. Zero or a changed count expires the record. Count also participates in duplicate detection. Eligibility is tactical. |
| `0x2d2b730`, `0x2d2b760`, `0x2d2b820`, `0x2d2b850` | Consider Raze uses type 0xdac0133b, blocker 0xf510ddc3, an owner-wide conquest scan and tactical phase eligibility. |
| `0x2d2c910`, `0x2d2c940`, `0x2d2c9e0`, `0x2d2c9f0` | Fill Civic Slot uses type 0x6331a2b6, blocker 0xa0064eea and strategic phase eligibility. The needed check jumps to the base predicate. |
| `0x1fcd080`, `0x2d2cae0`, `0x2d2caf0` | Use roster size and the two global flags for required cities and optional slots. |
| `0x2d2f000`, `0x2d2f360`, `0x2d2f4a0–0x2d2f640`, `0x2d30ad0`, `0x2d30b90`, `0x2d31130`, `0x2d311e0` | Auto-notify, conditionally auto-activate, dismiss expired records, then remove all dismissed entries. A changed unit count can add a replacement before the earlier record is dismissed. |
| `0x2d2e1f0`, `0x2d30ec0`, `0x2ab70e0`, `0x2d313c0` | Automatic activation uses signed severity with threshold 3 on network games and 0 otherwise. Parameter `0xc362976f` bypasses the threshold. A positive lock preempts the first eligible unactivated entry and stops the pass. |
| `0x208e9e0`, `0x2d2f270`, `0x2d2f2d0`, `0x2d2f3d0`, `0x2d30850–0x2d309f0`, `0x2d30cd0`, `0x2d2dd80`, `0x2d2e450` | Manager component operations validate owner and ID sentinels and type 38. First numeric ID wins. An already dismissed match succeeds without delivery. Activation and dismissal store flags before sending events. |

## Verification and limits

`tests/blocking.cpp` exercises instruction-derived cases and callback order.
The archived catalog at
`c6-re/artifacts/linux-policy-obsolescence/native-1/rules/gameplay.sqlite`
(SHA-256 `c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e`)
confirms the Fill Civic Slot type hash, auto-notify flag, five slot types,
`POLICY_REQUIRE_CITIES=1` and `GOVERNMENT_ALLOW_EMPTY_POLICY_SLOTS=0`.
Expiry, phase selection and cleanup use synthetic player state.

A separate offline spot check used
`c6-re/artifacts/linux-unit-move-to/small-skip-67168-outer-1/inputs/notifications-initial.json`
(SHA-256 `396c99d0f6e2a9cad86cdf892938a8498d39b4bb3d4c7b0436a862c7a02298df`).
Selecting the one record with expiration RVA `0x2d2aab0` yielded a type
of −28491459 and default blocker 23669119, both equal to the initializer's
32-bit outputs. This checks two stored fields only. No live run or captured
comparison of selection, refresh, unit counts or event delivery was done.
The implemented paths have no RNG input. Effects and upstream queries are
external and their RNG behavior is unverified.

The manager assumes initialized, running gameplay. Callers provide resolved
definition fields, including `force_offline_activation` for a definition
forcing non-network auto-activation. The automatic list covers successful
creation of the supported decision types only. Data loading, allocation
failures, additional specialized notification classes, supersession hooks,
and downstream event processing remain outside this subset. Other raw types
use base instance behavior and are suitable only for base records.
Out-of-range array indices throw locally. Unknown decision initializers
are rejected. The component is standalone and has no driver, snapshot, UI
or match integration.

## Turn integration

Set `TurnEffects::notifications[id]` to a live `TurnNotifications` binding.
The scheduler supplies the current phase permissions, owner, human flag,
turn, local player, activity and network state. The caller owns the unit
and city spans, research and civic state, automatic definitions, configured
human and cloud flags. The same binding supplies the timer's three blocker
queries, the unit count pass and the first phase update. The manager virtual
slot at offset 0xc0 resolves to HasEndTurnBlocking in the pinned XP2 vtable.
The new integration checks use synthetic decisions and events.
