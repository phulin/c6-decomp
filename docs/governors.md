# Player governors

Linux XP2 `Player::TurnManager::DoTurnActivate` at `0x2ba0b60` calls the
governor manager at `0x2ba0cd2`, after unit activation and before trade.
[Governors::DoTurn](../src/governors.cpp) walks active slots in index order.
The [function records](functions/governors.tsv) identify 62 implemented
addresses and five partial ones. [Tests](../tests/governors.cpp) exercise
each entry directly.

## State and order

The player manager owns instances, promotion flags, free slots and generation
bits. Blocks add eight slots at a time. A new ID combines the next high
16 bits with the chosen slot. Sites borrow cities by owner and unsigned ID.
Their ordered map compares ID first, then unsigned 16-bit owner. The city
component type is constant. Supply the same mutable player as in
`identity::Context::alive`, all owned cities, eligible foreign cities, and
the resolved rule collections. Keep these references and modifier definition
order stable. Call `sync()` after importing or directly editing instance state.
Ordinary manager operations maintain these views themselves.

* Title grants to majors add positive deltas with signed 32-bit wrapping
  and clamp to the initialized promotion count. All major deltas report,
  including negative removals. Granting a point resets the decision flag.
  Appointment and elective promotion remain external choices. Check
  `CanEarnPromotion` before an elective grant. The underlying
  `PromoteGovernor` also grants base abilities and skips this check.
* Assignment displaces the destination's current governor first. Removal
  clears establishment, dispatches while the old city is still resolvable,
  then clears the ID and recalculates conversion trends. A new assignment
  checks retained site time immediately. The [identity](identity.md) city
  gets direct pressure immediately from its owner's governor. Nearby
  sources and ignore-pressure counters use each manager's slot order.
* A turn updates site time before checking neutralization. First insertion
  skips the threshold test. A later hit can establish the governor and
  freeze the counter. Old positive counts decay, with erasure delayed
  until a later visit sees a nonpositive value. The invalid unassigned key
  participates even though its query returns zero. Indefinite neutralization
  substitutes 99 for a nonpositive counter. The decrement still edits the
  raw value and reports before the unconditional per-governor report.
* Establishment attaches held promotions in modifier definition order.
  The [yield](city_yield.md) component receives live percentage changes and
  established title count. An established promotion attaches only its own
  rows. Modifier effects also support nearby pressure, pressure per title
  and ignore-pressure counts. The [district purchase effects](purchase.md)
  set the city's gold permission and adjust the governor's faith grant count.
  Assignment updates conversion trends without directly increasing
  stored loyalty.

## Evidence and limits

The pinned Linux XP2 module SHA-256 is
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
Inspection used the Linux inventory, matching disassembly and the supplied
`c6-re/docs/linux-governor-lifecycle.md`, `linux-governor-base-effects.md`
and `linux-governor-notification-expiry.md`. The static source receipts
are in `c6-re/evidence/linux/governor-{assignment,legality,lifecycle}-source.json`.
The title cap direction follows the actual assignment at `0x2b0c740`.
The stock rules snapshot under `linux-small-trade-route/native-small-trade-route-2`
has a five-turn base and an appointment parameter of eight.

An offline comparison against the supplied
`c6-re/artifacts/linux-governor-appointment/native-3/action/*-governor.json`
matched 14 fields at 12 checkpoints. These were before, civic-2, appointed,
assigned and rounds 1–8. The fields were points, spent, cap, considered,
appointed, established, site turns, titles, pressure, science and culture
yields and modifiers, and loyalty. TestCapture keeps those expectations.
The title grant, actions, initial city yield sources and the population
increase on round eight are inputs. Loyalty starts saturated at 100. The
direct pressure test checks its contribution independently.

| Checkpoint | Site turns | Established | Each modifier | Science Q8 | Culture Q8 |
|---|---:|---|---:|---:|---:|
| Assignment | 0 | No | 0 | 640 | 332 |
| Round 4 | 4 | No | 0 | 640 | 332 |
| Round 5 | 5 | Yes | 15 | 736 | 381 |
| Round 8 | 5 | Yes | 15 | 883 | 470 |

Other cases, including displacement, foreign assignments, neutralization,
nonzero nearby pressure and reporting order, have synthetic tests. No
original engine was run. The modeled leaves consume no RNG. External
subscribers, campaign RNG and complete turn state were not compared.

The two assignment predicates omit optional rejection text. The three
partial game event handlers can use resolved unconditional rows directly
or bind the dynamic modifier system described below.
Use unlocked yield inputs and reset city effects separately at initialization.
Supply diplomacy, influence, visibility, optional era ordering, Congress
favor, notification and blocking callbacks when applicable. Signal hooks
observe dispatch before the modeled modifier handler. Appointment expiry is
available as a query. The manager does not route notifications or implement
AI choices, save loading, logging or presentation.

## Dynamic promotion bonuses

[GovernorEffects](../include/c6/governor_effects.hpp) binds a player's
promotion rows to the [modifier manager](modifiers.md). Supply the
corresponding definitions in row order, plus a requirement resolver if
needed. Install the binding before assignment and destroy it before the
governors, effect targets and their callbacks. It uses a per-player object
pool and local modifier IDs. The governor's gameplay identity includes
the player, the full recycled ID with generation, subtype and subvalue.
The governor resolves the assigned city again at each effect call. A
reassignment clears the old owner's modifiers while the old city is
still accessible. Dropping the binding or resetting the roster releases
the remaining objects. Other object types and cross-player global pooling
are outside this adapter.

The [function records](functions/governor_effects.tsv) cover the Linux
object and player accessors. The [unit tests](../tests/governor_effects.cpp)
check a requirement-gated pressure contribution, a promotion adding
pressure per title, removal and reset. The [scheduler test](../tests/city_turn.cpp)
attaches the two separate Librarian rows identified by
`c6-re/docs/linux-governor-base-effects.md` through COLLECTION_OWNER.
It verifies both +15 percent bonuses and explicitly delivers the removal
event to check reversal. That final event is synthetic. The ordered
membership and effect checks use the pinned XP2 disassembly and local
rules evidence. No original engine comparison ran for this integration.

## City requirements

The [governor leaves](functions/governor_requirements.tsv) use the common
[requirement system](requirements.md). Route the gameplay signals through
`GovernorSignals::Dispatch`. The test first asks the subject for a city
interface. It tries the context only if that interface is missing. A valid
interface can still report no assigned city. Event handlers check the
subject alone and compare city component IDs before reevaluation.

| Leaf | Condition after finding an assigned governor | Events that invalidate it |
| --- | --- | --- |
| CityHasGovernor | Established by default | Established, assigned, removed |
| CityHasGovernorWithXTitles | Established by default and title count at least Amount | Established, removed, any governor promotion |
| CityHasSpecificGovernorPromotion | Established by default and has GovernorPromotionType | Established, removed |

All three accept a false Established argument. Amount defaults to zero
and uses the integer part of the signed Q8 argument. Supply a valid
promotion index for the third leaf. A promotion alone does not invalidate
that leaf. Its cached state can differ from a direct test until a matching
city event.

The [direct tests](../tests/governor_requirements.cpp) use synthetic
signals and an establishment call on a live governor. They cover city
mismatch, subject and context lookup, title thresholds and subscription
differences. Evidence comes from `c6-re/docs/linux-governor-base-effects.md`
and the XP2 instructions at `0x23b1150`, `0x23b1660` and `0x23b1fc0`
and their test and callback bodies. No native comparison ran.

The [attachment test](../tests/governor_effects.cpp) puts the two-title
condition on a domestic pressure modifier. The live promotion signal
activates the modifier through the cached requirement. A simulated removal
signal reverses it while the independent per-title effect remains attached.
Reestablishment restores pressure once, and final detachment clears both.
