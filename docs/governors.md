# Player governors

Linux XP2 `Player::TurnManager::DoTurnActivate` at `0x2ba0b60` calls the
governor manager at `0x2ba0cd2`, after unit activation and before trade.
See the [manager and effect records](functions/governors.tsv).
The [modifier object](functions/governor_effects.tsv) and
[requirements](functions/governor_requirements.tsv) have separate records.

## State and order

The player component registry stores the index returned when it registers
Governors. Governor effects resolve the game through the society manager,
game eras or the identity player's parent. A foreign assignment changes
the plot location while the governor's owner still determines its team.

The player manager owns instances, promotion flags, free slots and generation
bits. Blocks add eight slots at a time. A new ID combines the next high
16 bits with the chosen slot. The city
component type is constant.
Ordinary manager operations maintain these views themselves.

Initialize at `0x2b09920` uses the player bound at manager construction
and invokes Reset. The relocation at `0x3adb6e0` confirms the virtual
call target. The empty Uninitialize leaves the active roster intact.
Roster iteration and count expose occupied slots, excluding available
capacity. The mutable assignment query returns the first matching city
component ID. The title expiry and favor paths
read the manager's current counters.

* Title grants to majors add positive deltas with signed 32-bit wrapping
  and clamp to the initialized promotion count. All major deltas report,
  including negative removals. Granting a point resets the decision flag. Check
  `CanEarnPromotion` before an elective grant. The underlying
  `PromoteGovernor` also grants base abilities and skips this check.
* Assignment displaces the destination's current governor first. Removal
  clears establishment, dispatches while the old city is still resolvable,
  then clears the ID and recalculates conversion trends. The [identity](identity.md) city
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

## Evidence

The pinned Linux XP2 module SHA-256 is
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`. The static source receipts
are in `c6-re/evidence/linux/governor-{assignment,legality,lifecycle}-source.json`.
The title cap direction follows the actual assignment at `0x2b0c740`.
The stock rules snapshot under `linux-small-trade-route/native-small-trade-route-2`
has a five-turn base and an appointment parameter of eight.

The fields were points, spent, cap, considered,
appointed, established, site turns, titles, pressure, science and culture
yields and modifiers, and loyalty. TestCapture keeps those expectations. Loyalty starts saturated at 100.

| Checkpoint | Site turns | Established | Each modifier | Science Q8 | Culture Q8 |
|---|---:|---|---:|---:|---:|
| Assignment | 0 | No | 0 | 640 | 332 |
| Round 4 | 4 | No | 0 | 640 | 332 |
| Round 5 | 5 | Yes | 15 | 736 | 381 |
| Round 8 | 5 | Yes | 15 | 883 | 470 |

Appointment expiry is
available as a query. The manager does not route notifications or implement
AI choices, save loading, logging or presentation.

## Assignment queries

The type overload at `0x2b0b3b0` forwards it for the first matching
active governor after resolving the city. The instance overload at
`0x2b0b4a0` writes key `0x87150719` for an unrevealed city or war with
an otherwise eligible city-state or foreign civilization. Other rejections
and success preserve the map. A city-state needs both contact and token
eligibility before the war check. The major-civilization branch skips both.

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

Repeated IDs refer to the same effect. The governor's gameplay identity includes
the player, the full recycled ID with generation, subtype and subvalue.
The governor resolves the assigned city again at each effect call. A
reassignment clears the old owner's modifiers while the old city is
still accessible. For mixed object types
`GameEffects::Objects::Governor::Less` at `0x23ec0b0` compares the other GUID against the
governor GUID in memory byte order. Generic untyped objects use a zero GUID.

The establishment and promotion handlers at `0x23e5ae0` and `0x23e60e0`
select held references in row order and resolve every matching modifier ID
before creating an owner or activating a bonus. A missing definition is
skipped. Promotion filters to the reported title. The removal handler at
`0x23e5ee0` obtains an owner even if the governor has no active modifiers
and calls `ObjectDestroyed`.

The [function records](functions/governor_effects.tsv) cover the Linux
object and player accessors.

## City and city-state bonuses

The per-title effect at `0x23a3ee0` converts Amount from signed Q8 to an
integer and back to Q8 before modifying the city's percentage. Each change
reports the city and yield at `0x2897650`. City yield calculations read the
current established title count, so granting another title can immediately
increase a previously attached bonus. The amenity effect at `0x23a2a40`
uses the bound `Site::amenities` growth source. Ordinary yield adjustments
at `0x23491f0` read separate buffers of up to 32 yield indices and Q8
amounts.

The effects starting at `0x23ad9f0`, `0x23adb00`, `0x23adca0` and
`0x23dca60` resolve the assigned city's owner and recheck whether it can
receive influence from the governor's owner on both application and
removal. Missing assignments and blocked influence produce successful
no-ops. A bound [envoy manager](influence.md) receives luxury and strategic
copy counts, virtual tokens and percentage changes. Its normal token
processing handles suzerainty.

## City requirements

The [governor leaves](functions/governor_requirements.tsv) use the common
[requirement system](requirements.md). A valid
interface can still report no assigned city. Event handlers check the
subject alone and compare city component IDs before reevaluation.

| Leaf | Condition after finding an assigned governor | Events that invalidate it |
| --- | --- | --- |
| CityHasGovernor | Established by default | Established, assigned, removed |
| CityHasGovernorWithXTitles | Established by default and title count at least Amount | Established, removed, any governor promotion |
| CityHasSpecificGovernorPromotion | Established by default and has GovernorPromotionType | Established, removed |

The three names come from `0x23b1130`, `0x23b1640`
and `0x23b1fa0`. All three accept a false Established argument. Amount
defaults to zero and uses the integer part of signed Q8. The native vector lookup assumes a
valid index. A promotion alone does not invalidate
that leaf. Removal signals run while the old city ID remains visible.
A cached CityHasGovernor with Established=false can therefore remain met
until another matching signal, even though testing again after the ID
clears returns NotMet.

Evidence comes from `c6-re/docs/linux-governor-base-effects.md`
and the XP2 instructions at `0x23b1150`, `0x23b1660` and `0x23b1fc0`
and their test and callback bodies.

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
pressure, followed by both assignment permissions. Missing rows default to
false. Identity reads the four nearby pressure fields separately and
multiplies the per-title amount by the current count.

Three promotion effects operate on the governor's own state. The initializer takes the
integer part by arithmetic right shift, with zero for a missing value.

* `AdjustGovernorAlliancePoints` changes the signed alliance counter by
  Amount. [Alliance accrual](relations.md) at `0x2983699` adds only
  positive values from established governors.
* `AdjustGovernorGrievenceScore` uses the native spelling. Application
  appends a Score and Turns pair. Removal drops all matching pairs,
  preserving the order of the others. At `0x2985529` the grievance calculation subtracts
  this sum for an established governor at the holder's capital.
* `AdjustPreventStructuralDamage` adds one for Prevent=true and
  subtracts one for false or missing. Removal reverses the change.
  [Disaster damage](disaster_damage.md) checks establishment and a
  strictly positive count.

These paths were checked against the pinned Linux disassembly and
`c6-re/evidence/linux/governor-initialize.asm`. These are the three COLLECTION_OWNER bonuses
in the archived `linux-small-trade-route/native-small-trade-route-2/rules/gameplay.sqlite`.
