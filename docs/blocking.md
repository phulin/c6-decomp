# End-turn decisions

`GameCore::Reporting::Notification::Manager` owns 64 ordered player lists and per-player unsigned
next IDs. The scheduler still owns first-update invalidation.
The manager reads the blocker even on a completed turn. Refresh runs an
update between two reads.

[Delivering the city command](city_transfer.md)
separately requires strategic permission.

Include the automatic definition when
using stock rules. The manager checks the current [slots and unlocks](policies.md)
each time it evaluates the notification. Anarchy, a missing required city
or insufficient unlocked cards for the entire government expires it.
Ordinarily any opening is enough to keep it pending. When the rules allow
empty slots, the notification requires every slot to be open. This equality
also holds for zero slots.

The starting-government change
flags only apply to humans through elapsed turn one. The player must
still have a city and a civic completion this turn. The blocker survives
until the player considers a change if either the starting condition or
a government unlock applies.

A missing
center is skipped. The ordered scan makes a Range Attack request with
empty arguments and calls the live command manager without preview.
A ready city keeps the notice alive. This notice has no blocker.

## Sending gameplay notifications

The one, two and four value calls accept signed integers, booleans and a
location under key `0x8c468e3c`. The supplied stock defeat call at
`0x2a33236` combines all three. Repeated keys take the last value. Automatic initialization skips
definition text. Null definition fields preserve the current string and
present empty fields clear it.

Reciprocal player events also
match reversed pairs. Only Pride Moment Recorded calls the base duplicate
check before comparing its extra key.

## Refresh and ownership

Initializing the manager replaces all 64 lists. Initializing
one list changes its owner and resets its counter, preserving its entries.
`Uninitialize` releases each list in order. Cloud play with no attached game skips auto-activation.
Automatic sending and activation check acceptance independently. Expiry
and cleanup still run during game teardown.

Registered decision types have separate pools. An absent creator or a
creator returning no instance falls back to the base pool. Rejected and cleaned instances return
to their pools. The player component ID stores
the signed 16-bit owner and type below the unsigned 32-bit ID. `Reset`
writes -1 to the owner and all ones to the ID. `IsInvalid` requires
both sentinels, while `IsValid` requires both fields to be populated.
A half-cleared ID therefore fails both tests.

Addition appends before the notification's `OnAdd`, captures its
component ID, reports the addition and checks every other occurrence
for supersession, including dismissed entries.

A new deal or demand statement removes the directed pending deal and asks the
existing diplomacy scans to dismiss older offers before the added event.
For the same sender, supersession sets the earlier session's expiry flag.
When both statement types belong to group `0x054a5044`, this requires
a strictly later added turn. Dismissal and removal happen in their own
passes. Session activation can queue a restore message. The stock
session definition disables automatic activation.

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
| `0x2d2d640–0x2d2d7e0`, `0x2d2de30`, `0x2d2e5b0`, `0x2d2f700` | Severity hashes and direct indices, retained identity, definition then parameter overrides, release and LIFO creation. |
| `0x2d2ee00–0x2d2ef40`, `0x2d307a0–0x2d30840`, `0x2d2f120` | Owner lifecycle, acceptance and rejection of detached instances. |
| `0x2d2a4d0–0x2d2a570`, `0x2a59e30` | City Range Attack counts, eligibility and ordered command queries. |
| `0x2d2b540–0x2d2b600`, `0x2b2bf50` | Civic completion, unlock, starting-government clause and consideration flag. |
| `0x2d30c40`, `0x2d2e4b0–0x2d2e4e0`, `0x2d2bb30–0x2d2c180`, `0x2913620`, `0x291b100`, `0x2c75900`, `0x2aa9300` | Skip self by object identity. Session add and supersession, war and deal expiry, signed lock count and offer removal. |

## Evidence

The archived catalog at
`c6-re/artifacts/linux-policy-obsolescence/native-1/rules/gameplay.sqlite`
(SHA-256 `c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e`)
confirms the Fill Civic Slot type hash, auto-notify flag, five slot types,
`POLICY_REQUIRE_CITIES=1` and `GOVERNMENT_ALLOW_EMPTY_POLICY_SLOTS=0`.
The same catalog lists six automatic definitions in row order.

Selecting the one record with expiration RVA `0x2d2aab0` yielded a type
of −28491459 and default blocker 23669119, both equal to the initializer's
32-bit outputs. This checks two stored fields only.

The input is the original passive trace under
`artifacts/linux-notification-lifecycle/native-passive-1/observations.jsonl`
(SHA-256 `aa81095ebdea3c091cb910e8335d68d6277a4f047445329020de4192c572c9d6`).
Starting at the first selection after auto-notify, the comparator
matched 40 rows. These cover 24 eligibility and field reads across two
scans, two returned identities, one activation and its argument, the
next ID, nine survivors and three releases in pool order. It tests
selection, base activation, the automatic activation pass and cleanup
using the captured inputs.

Offline
activation uses `force_offline_activation` for definitions that suppress
the single-player icon. The manager registers the six stock automatic
classes, production, Consider Raze and the event-driven classes below. Unknown decision initializers throw. Unregistered types use
base behavior. A custom activation that immediately selects the same
unlocked record again throws locally to avoid an infinite loop.
Out-of-range player indices throw.

## Turn order

The manager virtual
slot at offset 0xc0 resolves to HasEndTurnBlocking in the pinned XP2 vtable.

## Event-driven decisions

After the external player acts, refresh with the same sources. Considering the envoy choice
clears the blocker and leaves the token available.

| Pending decision | Source and expiry |
| --- | --- |
| Choose Pantheon, Religion or Belief | Pantheon eligibility includes faith. Earned beliefs keep the founding choice pending before founding, then the belief choice until the earned count is filled. |
| Choose Escape Route or Dragnet Priority | Only a human with an escaping spy has a pending escape. Dragnet Priority always expires. XP2 calls the tracking query for humans and overwrites its result. |
| Choose Artifact Player | Any choosing unit with a home building keeps this tactical blocker pending. |
| Consider Disloyal City | A rebellion marker anywhere in that roster keeps the tactical choice open. |
| Foreign City Became Free City | The base deadline runs first. The city must still exist at the reported location and be free of delayed death. |
| Claim Great Person, Give Influence Token | The human needs a current claim or a positive unconsidered token balance with an eligible recipient. |
| Governor Appointment, Promotion, Opportunity or Idle | The first three check unspent points, the last checks for idle governors. Considering a title clears all four. |
| Commemoration Available | Requires tactical permission. |
| Acknowledge Emergency | The first incomplete unexamined entry wins, independent of its expiry bit. |
| Congress in Session, Results or Consider Congress | Session completion is tested against the current turn. Results ignore the base deadline and require dismissal. Both are valid in every phase. Consider Congress uses the special-session rules and the player's last consideration turn. |
| Player Defeated | Converted parameters `0xf06a2af2` and `0x2c48e22f` provide the defeated player and session flag. Activation sets the separate expiry flag, optionally requests statement `0x07ad627c` with the local player via `NotificationEffects::RequestSession`, then dismisses. |
| Promote Unit | Use the record's owned `promotion` as the existing [unit activation](unit_activation.md) and removal handlers' group. Its target follows the surviving units. Expiry reads group size independently of the duplicate count. |

The [Congress](congress.md) proposal query appends parallel type hashes,
targets and restriction reasons. It visits alive majors who have met the
proposer, plus the proposer. Pending hostile emergencies allow a member
to propose against another player. Non-hostile emergencies require a
self-proposal. A blocked interval takes priority over an existing
discussion. The search can complete an emergency and set its end to its
start when confirmation produces a result, even during a blocked interval. The regular and special segments skip the search.

The second founder lookup at
`0x2d2a178` requires a positive type after a missing founder, which cannot
occur with the same stable religion table. The defeat dismissal call
resolves through the relocation at `0x3af64f8`.
