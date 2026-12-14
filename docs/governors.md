# Player governors

Linux XP2 `Player::TurnManager::DoTurnActivate` at `0x2ba0b60` calls the
governor manager at `0x2ba0cd2`, after unit activation and before trade.
[Governors::DoTurn](../src/GameCore/Player/Governors.cpp) walks active slots in index order.
See the [manager and effect records](functions/governors.tsv). [Tests](../tests/GameCore/Player/Governors.cpp) exercise the manager directly.
The [modifier object](functions/governor_effects.tsv) and
[requirements](functions/governor_requirements.tsv) have separate records.

## State and order

The player component registry stores the index returned when it registers
Governors. Supply a `GovernorComponent` factory that borrows the same manager
as upkeep. Both `Governors::Get` and `Governors::Edit` resolve the slot on
each call. Governor effects resolve the game through the society manager,
game eras or the identity player's parent. A foreign assignment changes
the plot location while the governor's owner still determines its team.

The player manager owns instances, promotion flags, free slots and generation
bits. Blocks add eight slots at a time. A new ID combines the next high
16 bits with the chosen slot. Sites borrow cities by owner and unsigned ID.
Their ordered map compares ID first, then unsigned 16-bit owner. The city
component type is constant. Supply the same mutable player as in
`Simulation::Identity::Context::alive`, all owned cities, eligible foreign cities, and
the resolved rule collections. Keep these references and modifier definition
order stable. Call `sync()` after importing or directly editing instance state.
Ordinary manager operations maintain these views themselves.

Initialize at `0x2b09920` uses the player bound at manager construction
and invokes Reset. The relocation at `0x3adb6e0` confirms the virtual
call target. The empty Uninitialize leaves the active roster intact.
Roster iteration and count expose occupied slots, excluding available
capacity. The mutable assignment query returns the first matching city
component ID. Awareness and membership queries take their results from
the [society manager](secret_societies.md) when bound, falling back to
the owner's supplied state. The title expiry and favor paths
read the manager's current counters. Direct `TestManager` checks these
paths and pressure synchronization with synthetic definitions and
the pinned Linux disassembly. Logging and archive tracking are omitted.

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

Use unlocked yield inputs and reset direct city effects separately at initialization.
Supply optional era ordering, Congress favor, notification and blocking
callbacks when applicable. Signal hooks
observe dispatch before the modeled modifier handler. Appointment expiry is
available as a query. The manager does not route notifications or implement
AI choices, save loading, logging or presentation.

## Assignment queries

Both overloads of `CanAssignGovernor` accept an optional `AssignmentReasons`
map. The type overload at `0x2b0b3b0` forwards it for the first matching
active governor after resolving the city. The instance overload at
`0x2b0b4a0` writes key `0x87150719` for an unrevealed city or war with
an otherwise eligible city-state or foreign civilization. Other rejections
and success preserve the map. The values are localization keys for the host
to translate. Neutralization precedes reveal, which precedes the check for
an unchanged assignment. A city-state needs both contact and token
eligibility before the war check. The major-civilization branch skips both.

Bind `Governors::visibility` for current reveal state and `Governors::envoys`
for live diplomatic relations and influence eligibility. The latter requires
initialized player and diplomacy slots for both participants. Without these
bindings, the predicates read the supplied site flags and player contacts.
`Rules::FindGovernor` at `0x20e9880` tries the collection index first, then
the type hash. Initialized hashes must be unique. Event handlers use only
the collection index.

`Rules::assignment_rules` holds the ordered GovernorCannotAssign definitions.
Null entries, false flags and other hashes have no effect. The existing
`Definition::cannot_assign` flag can also represent a prejoined positive row.
The promotion handler at `0x23e60e0` accepts an unestablished governor on
a matching positive restriction. The call at `0x23e614b` reads this table
directly. Society membership alone does not enable a promotion effect.

## Dynamic promotion bonuses

[GovernorEffects](../include/GameEffects/Objects/Governor.hpp) binds a player's
promotion rows to the [modifier manager](modifiers.md). Supply the
modifier IDs on the promotion rows or provide corresponding definitions
in row order. Repeated IDs refer to the same effect. Provide a requirement
resolver for gated bonuses. Install the binding before assignment and destroy it before the
governors, effect targets and their callbacks. It uses a per-player object
pool and local modifier IDs. The governor's gameplay identity includes
the player, the full recycled ID with generation, subtype and subvalue.
The governor resolves the assigned city again at each effect call. A
reassignment clears the old owner's modifiers while the old city is
still accessible. Dropping the binding or resetting the roster releases
the remaining objects. Cross-player global pooling remains external. For mixed object types
`GameEffects::Objects::Governor::Less` at `0x23ec0b0` compares the other GUID against the
governor GUID in memory byte order. Concrete modifier classes supply their
type GUID. Generic untyped objects use a zero GUID.

The establishment and promotion handlers at `0x23e5ae0` and `0x23e60e0`
select held references in row order and resolve every matching modifier ID
before creating an owner or activating a bonus. A missing definition is
skipped. Promotion filters to the reported title. The removal handler at
`0x23e5ee0` obtains an owner even if the governor has no active modifiers
and calls `ObjectDestroyed`. Supply the dynamic system for stack limits,
subscriptions and owner destruction. Without a binding, resolved unconditional
rows apply directly and are reversed at removal.

The [function records](functions/governor_effects.tsv) cover the Linux
object and player accessors. The [unit tests](../tests/GameEffects/Objects/Governor.cpp)
check a requirement-gated pressure contribution, a promotion adding
pressure per title, removal and reset. The [scheduler test](../tests/GameCore/City/Turn.cpp)
attaches the two separate Librarian rows identified by
`c6-re/docs/linux-governor-base-effects.md` through COLLECTION_OWNER.
It verifies both +15 percent bonuses and explicitly delivers the removal
event to check reversal. That final event is synthetic. The ordered
membership and effect checks use the pinned XP2 disassembly and local
rules evidence. No original engine comparison ran for this integration.

## City and city-state bonuses

The per-title effect at `0x23a3ee0` converts Amount from signed Q8 to an
integer and back to Q8 before modifying the city's percentage. Each change
reports the city and yield at `0x2897650`. City yield calculations read the
current established title count, so granting another title can immediately
increase a previously attached bonus. The amenity effect at `0x23a2a40`
uses the bound `Site::amenities` growth source. Ordinary yield adjustments
at `0x23491f0` read separate buffers of up to 32 yield indices and Q8
amounts. Effect initializers accept resolved arguments from the host.

The effects starting at `0x23ad9f0`, `0x23adb00`, `0x23adca0` and
`0x23dca60` resolve the assigned city's owner and recheck whether it can
receive influence from the governor's owner on both application and
removal. Missing assignments and blocked influence produce successful
no-ops. A bound [envoy manager](influence.md) receives luxury and strategic
copy counts, virtual tokens and percentage changes. Its normal token
processing handles suzerainty. Supply the manager's resource and deal
state for actual luxury imports.

`TestEnvoys` uses live synthetic contact, war, influence and visibility
records. Two virtual tokens plus a 50 percent promotion cross the
three-token threshold. Unassignment restores the counters and removes
suzerainty. `TestCityEffects` checks a science yield of 640, 704 and 768
in Q8 before establishment, with one title and with two. These tests
and the modifier selection and rejection cases use pinned disassembly
and synthetic inputs. No additional original-engine comparison ran.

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

Register each leaf by its native type name with `GovernorQueries::Register`
and supply `GovernorQueries::arguments` to resolve the individual definition
during initialization. The three names come from `0x23b1130`, `0x23b1640`
and `0x23b1fa0`. All three accept a false Established argument. Amount
defaults to zero and uses the integer part of signed Q8. Supply a valid
promotion index for the third leaf. The native vector lookup assumes a
valid index. The standalone test returns NotMet for an invalid one. A promotion alone does not invalidate
that leaf. Its cached state can differ from a direct test until a matching
city event. Removal signals run while the old city ID remains visible.
A cached CityHasGovernor with Established=false can therefore remain met
until another matching signal, even though testing again after the ID
clears returns NotMet. The registry test covers assignment, five turns,
promotion, removal and immediate reestablishment with retained site time.

The [direct tests](../tests/GameEffects/Requirements/Governor.cpp) use synthetic
signals and an establishment call on a live governor. They cover city
mismatch, subject and context lookup, title thresholds and subscription
differences. Evidence comes from `c6-re/docs/linux-governor-base-effects.md`
and the XP2 instructions at `0x23b1150`, `0x23b1660` and `0x23b1fc0`
and their test and callback bodies. No native comparison ran.

The [attachment test](../tests/GameEffects/Objects/Governor.cpp) puts the two-title
condition on a domestic pressure modifier. The live promotion signal
activates the modifier through the cached requirement. A simulated removal
signal reverses it while the independent per-title effect remains attached.
Reestablishment restores pressure once, and final detachment clears both.

## Instance state and recurring effects

Construction at `0x2a36b30` sets the invalid ID, owner, type and city,
clears counters and flags and calls `Initialize` at `0x2a36c30`. The
initializer sizes and clears the promotion flags and clears grievance
entries. Calling it again preserves assignment, site time and the other
counters. The separate `Uninitialize` at `0x2a36cc0` clears site time,
promotion flags and grievances but retains the cached promotion count.
The copy constructor and destructor use ordinary C++ ownership.
The roster helper calls `SetID` immediately before returning the new
instance. Appointment then sets owner, type and name before reporting
pressure, followed by both assignment permissions. The XP2 permission
is supplied on the joined governor definition. Missing rows default to
false. Identity reads the four nearby pressure fields separately and
multiplies the per-title amount by the current count.

Three promotion effects operate on the governor's own state. Supply
resolved numeric arguments in signed Q8. The initializer takes the
integer part by arithmetic right shift, with zero for a missing value.

* `AdjustGovernorAlliancePoints` changes the signed alliance counter by
  Amount. [Alliance accrual](relations.md) at `0x2983699` adds only
  positive values from established governors.
* `AdjustGovernorGrievenceScore` uses the native spelling. Application
  appends a Score and Turns pair. Removal drops all matching pairs,
  preserving the order of the others. Every interval dividing the
  supplied game turn contributes its score, including duplicates and
  negative values. At `0x2985529` the grievance calculation subtracts
  this sum for an established governor at the holder's capital. The
  simulator throws on zero intervals or signed division overflow where
  native integer division would fault.
* `AdjustPreventStructuralDamage` adds one for Prevent=true and
  subtracts one for false or missing. Removal reverses the change.
  [Disaster damage](disaster_damage.md) checks establishment and a
  strictly positive count. The host resolves the city's assigned governor.

These paths were checked against the pinned Linux disassembly and
`c6-re/evidence/linux/governor-initialize.asm`. The [instance tests](../tests/GameCore/Player/Governors.cpp)
cover repeated initialization, copy lifetime, wrapped counters, duplicate
removal and invalid divisions. The [modifier test](../tests/GameEffects/Objects/Governor.cpp)
checks establishment, promotion and unassignment using Amount 2, Score 1,
Turns 1 and Prevent enabled. These are the three COLLECTION_OWNER bonuses
in the archived `linux-small-trade-route/native-small-trade-route-2/rules/gameplay.sqlite`.
The test combines the three promotions on one synthetic governor.
The [relations](../tests/GameCore/Game/DiplomaticRelations.cpp) and [disaster](../tests/GameCore/Game/RandomEvents/Damage.cpp)
tests check the resulting point changes and damage roll suppression.
These cases use synthetic inputs. No new original-engine comparison ran.
