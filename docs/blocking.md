# End-turn decisions

`GameCore::Reporting::Notification::Manager` owns 64 ordered player lists and per-player unsigned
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
definitions in registration order. The manager filters their `auto_notify`
flags. For a production decision pass a `NotificationRequest` with
`automatic = false` and a city target to `Create`, then `Send` the detached
record. A targetless production decision normally expires immediately. Input spans and query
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

For Consider Government Change, bind the same policy context and the
configured era and start-era lookups. The starting-government change
flags only apply to humans through elapsed turn one. The player must
still have a city and a civic completion this turn. The blocker survives
until the player considers a change if either the starting condition or
a government unlock applies.

For City Range Attack, supply `CityDecision::center_commands` for each
resolved city center and the shared `command_definitions`. A missing
center is skipped. The ordered scan makes a Range Attack request with
empty arguments and calls the live command manager without preview.
A ready city keeps the notice alive. This notice has no blocker.

## Sending gameplay notifications

Bind [Simulation::Reporting::Recipient](../include/GameCore/Reporting/Notification.hpp) to the
same manager, decision inputs, update flags and events used for refresh. Pass
the complete definition span and a map when a parameter supplies a plot index.
Call `Simulation::Reporting::Send` from the gameplay observer. Its result identifies the
attached record or carries the invalid owner and ID. The plain type overload
checks the definition before acceptance, creates with player −1 and then
sends to the recipient. The manager ignores the subtype. All other overloads
check acceptance first, create for the recipient, apply any target, location,
message and summary in that order and send. A missing definition on those
paths still permits creation before rejection and release. Leave
`NotificationUpdate::create` empty for normal creation. This legacy override
replaces the entire factory call and receives only the definition and player.
Use the manager's registered creators for access to the request.

The one, two and four value calls accept signed integers, booleans and a
location under key `0x8c468e3c`. The supplied stock defeat call at
`0x2a33236` combines all three. Repeated keys take the last value. For a
converted parameter map use `NotificationParameters::SetInteger` to retain
integer keys and set the corresponding gameplay fields. Missing integer
lookups in the special duplicate checks use zero. The simulation stores
base strings without parsing or rendering. Automatic initialization skips
definition text. Null definition fields preserve the current string and
present empty fields clear it.

The registered technology and civic boost and discovery checks compare
type and the corresponding index. The two ordered pair checks apply to
dedication quests and emergency happenings. Reciprocal player events also
match reversed pairs. Only Pride Moment Recorded calls the base duplicate
check before comparing its extra key. These checks run on the candidate.
The [function records](functions/reporting_notification.tsv) and
[direct tests](../tests/GameCore/Reporting/Notification.cpp) cover the 25 send,
initialization, field and duplicate routines. Tests include research boost
delivery through the existing observer, city production blocker expiry and a
synthetic player defeat payload. They use static Linux XP2 instructions and
synthetic state. No live engine comparison covers these sends.

## Refresh and ownership

The default manager constructor calls `Initialize()` for existing turn
bindings. Initializing the manager replaces all 64 lists. Initializing
one list changes its owner and resets its counter, preserving its entries.
`Uninitialize` releases each list in order. The manager models an attached
game with a presence flag and accepts separate current configuration and
teardown inputs. Cloud play with no attached game skips auto-activation.
Automatic sending and activation check acceptance independently. Expiry
and cleanup still run during game teardown.

Registered decision types have separate pools. An absent creator or a
creator returning no instance falls back to the base pool. The optional
`NotificationUpdate::create` replaces the entire virtual creation call
and may itself return no instance. Rejected and cleaned instances return
to their pools. Reuse pops the last entry, resets gameplay fields and
retains its component ID and target type. The player component ID stores
the signed 16-bit owner and type below the unsigned 32-bit ID. `Reset`
writes -1 to the owner and all ones to the ID. `IsInvalid` requires
both sentinels, while `IsValid` requires both fields to be populated.
A half-cleared ID therefore fails both tests. The caller supplies
converted values in `NotificationParameters`. Pass no expiry delta for
an array-valued delta parameter. Pass `previously_active_this_turn` for
the additional turn on a positive base deadline.

Addition appends before the notification's `OnAdd`, captures its
component ID, reports the addition and checks every other occurrence
for supersession, including dismissed entries. Base hooks do nothing.
For a diplomacy session, bind a `DiplomacyNotification` to the existing
[diplomacy](diplomacy.md) manager, statement fields and per-owner notice
metadata, plus the message queue, deal context and a query returning
the war change turn only while at war. Call its `Initialize` after base
initialization. Keep these borrowed objects live until removal.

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

## Verification and limits

`tests/GameCore/Reporting/Notification/Manager.cpp` exercises instruction-derived cases and callback order.
The archived catalog at
`c6-re/artifacts/linux-policy-obsolescence/native-1/rules/gameplay.sqlite`
(SHA-256 `c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e`)
confirms the Fill Civic Slot type hash, auto-notify flag, five slot types,
`POLICY_REQUIRE_CITIES=1` and `GOVERNMENT_ALLOW_EMPTY_POLICY_SLOTS=0`.
The same catalog lists six automatic definitions in row order. The
government test uses Choose Tech, Command Units, City Range Attack,
Consider Government Change, Fill Civic Slot and Choose Civic in that
order and verifies blocker changes as decisions are resolved.
`tests/GameCore/City/Commands/RangeAttack.cpp` tests the live range query with visibility
changes and asserts unchanged RNG. These refresh tests use synthetic state.

A separate offline spot check used
`c6-re/artifacts/linux-unit-move-to/small-skip-67168-outer-1/inputs/notifications-initial.json`
(SHA-256 `396c99d0f6e2a9cad86cdf892938a8498d39b4bb3d4c7b0436a862c7a02298df`).
Selecting the one record with expiration RVA `0x2d2aab0` yielded a type
of −28491459 and default blocker 23669119, both equal to the initializer's
32-bit outputs. This checks two stored fields only.

The archived native comparison can be reproduced after building
`check_blocking` with the following command.

```sh
C6_RE_DIR=/home/phulin/c6-re python3 tests/blocking.py target/cpp/check_blocking
```

The input is the original passive trace under
`artifacts/linux-notification-lifecycle/native-passive-1/observations.jsonl`
(SHA-256 `aa81095ebdea3c091cb910e8335d68d6277a4f047445329020de4192c572c9d6`).
Starting at the first selection after auto-notify, the comparator
matched 40 rows. These cover 24 eligibility and field reads across two
scans, two returned identities, one activation and its argument, the
next ID, nine survivors and three releases in pool order. It tests
selection, base activation, the automatic activation pass and cleanup
using the captured inputs. It
does not exercise definition loading, creation, expiry, the full refresh,
event subscribers, save bytes or gameplay RNG. No engine ran for this
comparison. Additional static evidence is in the supplied Linux
notification lifecycle, pooled initialization, city-range and culture
notification research in `c6-re/docs`.

Definitions, player queries, the result of variant conversion, initial
pool contents and reporting subscribers remain external. Offline
activation uses `force_offline_activation` for definitions that suppress
the single-player icon. The manager registers the six stock automatic
classes, production, Consider Raze and the event-driven classes below.
Other specialized classes need bindings. Unknown decision initializers throw. Unregistered types use
base behavior. A custom activation that immediately selects the same
unlocked record again throws locally to avoid an infinite loop.
Out-of-range player indices throw. The simulation uses ordinary C++
resource lifetimes and omits text rendering, visual state and allocator effects.
No snapshot or complete match integration is implied.

## Turn integration

Set `TurnEffects::notifications[id]` to a live `TurnNotifications` binding.
The scheduler supplies the current phase permissions, owner, human flag,
turn, local player, activity and network state. The caller owns the unit
and city spans, research and civic state, decision sources, automatic
definitions, configured human and cloud flags. The same binding supplies the timer's three blocker
queries, the unit count pass and the first phase update. The manager virtual
slot at offset 0xc0 resolves to HasEndTurnBlocking in the pinned XP2 vtable.
The new integration checks use synthetic decisions and events.

## Event-driven decisions

[DecisionSources](../include/GameCore/Reporting/Notification/DecisionExpiry.hpp) borrows live gameplay
components through `PlayerDecisions::sources`. Bind the components needed
by the owner's pending records. Send a definition and a non-automatic
request through `Create` and `Send` when the gameplay event occurs.
After the external player acts, refresh with the same sources. The
[turn test](../tests/GameCore/Player/Processor.cpp) connects the influence observer's send and
update signals to the manager and processor. Considering the envoy choice
clears the blocker and leaves the token available. The host still sends
the signals and supplies the choices.

| Pending decision | Source and expiry |
| --- | --- |
| Choose Pantheon, Religion or Belief | Bind the game religions, owner's religion and world faith state. Pantheon eligibility includes faith. Earned beliefs keep the founding choice pending before founding, then the belief choice until the earned count is filled. |
| Choose Escape Route or Dragnet Priority | Supply the owner's spies and the ordered major unit views. Only a human with an escaping spy has a pending escape. Dragnet Priority always expires. XP2 calls the tracking query for humans and overwrites its result. |
| Choose Artifact Player | Supply the ordered archaeology components. Any choosing unit with a home building keeps this tactical blocker pending. |
| Consider Disloyal City | Bind each owned city's activation record. A rebellion marker anywhere in that roster keeps the tactical choice open. |
| Foreign City Became Free City | Bind the foreign city lookup by full component ID. The base deadline runs first. The city must still exist at the reported location and be free of delayed death. |
| Claim Great Person, Give Influence Token | Bind the timeline or the owner's influence, sender and recipient views. The human needs a current claim or a positive unconsidered token balance with an eligible recipient. |
| Governor Appointment, Promotion, Opportunity or Idle | Bind the owner's governors. The first three check unspent points, the last checks for idle governors. Considering a title clears all four. |
| Commemoration Available | Bind the era manager for the remaining choices and game presence. Requires tactical permission. |
| Acknowledge Emergency | Bind Congress with its attached emergency manager. The first incomplete unexamined entry wins, independent of its expiry bit. |
| Congress in Session, Results or Consider Congress | Session completion is tested against the current turn. Results ignore the base deadline and require dismissal. Both are valid in every phase. Consider Congress uses the special-session rules and the player's last consideration turn. |
| Player Defeated | Converted parameters `0xf06a2af2` and `0x2c48e22f` provide the defeated player and session flag. Activation sets the separate expiry flag, optionally requests statement `0x07ad627c` with the local player via `NotificationEffects::RequestSession`, then dismisses. |
| Promote Unit | Use the record's owned `promotion` as the existing [unit activation](unit_activation.md) and removal handlers' group. Its target follows the surviving units. Expiry reads group size independently of the duplicate count. |

The [Congress](congress.md) proposal query appends parallel type hashes,
targets and restriction reasons. It visits alive majors who have met the
proposer, plus the proposer. Pending hostile emergencies allow a member
to propose against another player. Non-hostile emergencies require a
self-proposal. A blocked interval takes priority over an existing
discussion. The search can complete an emergency and set its end to its
start when confirmation produces a result, even during a blocked interval.
Keep the proposal definitions, emergency definitions, turn and current
segment synchronized. The regular and special segments skip the search.

The [function records](functions/decision_expiry.tsv) and
[tests](../tests/GameCore/Reporting/Notification/DecisionExpiry.cpp) cover the pinned Linux XP2 expiry
callbacks, associated overrides and decision queries. The checks use
synthetic state and static control flow. The second founder lookup at
`0x2d2a178` requires a positive type after a missing founder, which cannot
occur with the same stable religion table. The defeat dismissal call
resolves through the relocation at `0x3af64f8`. The supplied
`c6-re/docs/linux-governor-notification-expiry.md` documents the appointment
query. The policy-obsolescence catalog above confirms all 21 registration
hashes and that none of these classes auto-notifies. Only Congress Results
auto-activates among these rows. No original engine was run for these checks.
