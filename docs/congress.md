# World Congress and diplomatic favor

The [function records](functions/congress.tsv) cover Linux XP2 gameplay methods. The ballot supports all 16 target kinds handled by `Resolution::InitializeTarget`. The order and string queries share 51 instances of the same search predicate. The order methods also include 16 empty submission templates. The resource hash helper at `0x2954890` is also covered by [deal messages](functions/deal_messages.tsv). The typed methods share C++ bodies with addresses listed in `TargetKind` declaration order.

## State and hooks

The resolution catalog keeps optional era names and raw hashes separately
from the resolved chronology indices used for admission. An absent
validator returns null. A supplied empty string still reaches the callback
because the branch at `0x2c569b1` checks the pointer.

The phase-start argument is compared with the two Congress segment hashes only when neither segment is live. In that case it can produce the closing event and per-major results notifications.

Player upkeep compares whole diplomatic victory points against the last reported balance. The notification sees the old balance. Per-turn sources are summed in signed Q8. The detailed view records the source and amount of each addition. The government step is conditional on a government, no anarchy and a strictly positive total. Suzerain percentages truncate separately for each minor. Grievances read the other living majors' balances against the player. CO₂ compares the previous world average with the player's current increment.

Each query reads those sources in XP2 order.

## Player state and effects

Envoy orders, trade routes and the Congress stream share the registered favor tables. The archive uses component type 0x54 for participants. `Reset` clears refunds, then resets the suzerain, envoy, route favor, slot and route modifier tables in that order. It preserves scalar balances, modifiers and turn markers. Uninitialization only invalidates the archive ID. Turn markers are runtime state. Every desire write reports event `0x23aceece`, including repeats.

The argument processor resolves definition names, flags and signed Q8 amounts at initialization. Each application and removal queries the current player subject.

* Numeric arguments convert with an arithmetic right shift by eight. Building and policy effects read the current amount on both application and removal. Tourism effects delegate to the culture conversion list.
* The emergency effect tests member and target separately. Both removal branches at `0x23d358f` and `0x23d35af` pass the stored amount with the same sign as application. `AddFavor` queries its context on each grant. An emergency uses the player's live member percentage, with signed truncation after multiplication.
* `PlayerSendOutGoldToEmergenciesOfType` takes raw Q8 gold and an emergency type hash. It visits current emergencies in store order, including completed multi-turn emergencies that ended one turn ago. The player must be a member and the target must be another player. Each matching target's treasury receives the amount. This effect leaves the member's balance unchanged and removal leaves the grants in place.
* The successful resolution refund initializer scans effects until it finds the specified option. Missing definitions and unmatched options still reach the percentage read at `0x23d3938`. The player keeps raw percentages until the capped query.
* `AdjustPlayerDiplomaticVP` reads `Amount`, `Divisor`, `Priority`, `Tooltip` and `VictoryResolution` from the modifier definition. It divides whole amounts before converting back to Q8. A zero divisor becomes one on the first read. Nonzero changes merge all top-level [stats](stats.md) steps with the tooltip hash, preserving unrelated rows and inserting the new nonzero sum before other rows of equal priority. The victory signal follows the write, including for a zero change that skips step editing. The inherited `SupportsRemove` returns true even though `Remove` returns false.

## Targets and gameplay validation

`ResolutionTarget` is an abstract interface. XP2 DWARF places the final value at `+0x8`, 64 choices
at `+0xc` and 64 typed vectors at `+0x110`. The constructors only install
vtable pointers and construct those vectors. The zeroed choices come from
value initialization in `Resolution::InitializeTarget` at `0x2c55c90`.
Copies retain the shared target. Moves transfer it. Replacing a ballot
releases the previous owner after installing the new one. On final release
the control block invokes the concrete destructor, as seen for Yield at
`0x2c63910` and `0x2c63960`.

* Each alive major starts with all alive majors for player targets, the current religions for religion targets, or the full collection for every other kind. Only the live slots are cleared and reset to −1.
* The string queries take the same manager as the typed ballot queries. Ordinary options export type strings except resources (names), players (`civilization_names` or `Unknown Civ`) and live religions (`religion_names` overrides the definition name).
* The native predicates at `0x2c4e860` and `0x2c4e880` compare the normalized index against the resolution type. Definition options and all 64 chosen slots use indices. Only final definition labels accept hashes. A missing entry drops out of the list or empties the corresponding slot. Religion labels require a live ID even for final targets. Players use unsigned decimal option and chosen labels (format `%u` at `0x2f17a3e`) and signed decimal final IDs. A chosen value of −1 clears its slot for every kind.
* `validate_targets` takes that definition, a voter and an ordered vector of unsigned hashes. Players use raw IDs. A failed processor leaves that voter's choices untouched. An absent map on success corresponds to an empty vector. Duplicates survive. For non-player targets, an in-range index takes precedence over hash lookup and unresolved entries disappear. The native calls are at `0x2c56a95` and `0x2c56c37`. The collection lookup order is visible in the resource instance at `0x1fe7d80`.
* Enable `Manager::stock_validation` for the expansion gameplay filters. A missing processor or an unknown event retains the unfiltered input. The live religion list still limits initial choices.
* Stock target filters cache lists for the script lifetime, including luxury resources. Resolution admission rechecks map counts each session. District eligibility rechecks prerequisite era indices against the current chronology. No Lua VM, custom processors or arbitrary variant-map conversions are embedded.
* With a different target kind, the base overloads at `0x2c610a0` through `0x2c61340` convert the value to a hash and invoke empty templates. The player overload at `0x2c61480` forwards the raw value. A query for the wrong kind returns a static empty vector for that requested kind. The native tallies allocate one entry per target definition, including unfounded religions. Player targets use 64 entries. The voter arrays always have 64 slots.

## Submitting a resolution choice

* The operation looks up the definition by index or hash and dispatches its target kind. The optional `target_kind` and `decide` callbacks can override these calls. A missing definition or unknown kind skips selection. Both `resolution_vote` and `resolution_selection` reach the same decision call for each of the 16 kinds. The vote path calls `SubmitResolutionVotes` first at `0x2b582f3`. Its return value does not gate the decision. An invalid selection leaves the earlier favor charge and vote in place.
* The manager's ballot searches use `GetIndex` at `0x29536b0`. An existing collection index takes priority. An out-of-range value must exceed `0x7ff` as an unsigned number to qualify as a hash. The separate definition query at `0x20388e0` searches by hash after an index miss without applying that threshold.
* `GetPossibleResolutionTargets` copies the first matching resolution's list for the voter. An absent resolution, null target or voter outside 0–63 preserves the output buffer. A mismatched kind replaces the buffer with an empty vector.
* `SubmitResolutionDecisionFromUi` is the gameplay handler for an order's selection position. `SubmitResolutionDecision` takes the target value directly and skips the list check. A negative direct value is rejected except for the unsigned promotion class overload at `0x204f840`. Its positional counterpart uses an unsigned bounds test at `0x20395ed`. Neither decision path imposes a phase or option check.
* `SubmitTargetAndOption` writes the option for a valid slot before dispatching to the target object. A direct submission with an absent target or mismatched kind can therefore change only the option and still succeed. Diagnostic vote logs are excluded.

## Session and voting behavior

* A regular session archives the current resolutions by type, sharing their target objects. A successful call replaces the mask with the indices resolved from the returned values. A failed call or absent processor retains the original all-true mask, including out-of-era rows. An empty successful result admits none.
* The manager draws up to three ordinary resolutions without replacement to fill up to two seats. With a spare draw only the **first** candidate is checked against the prior ballot. A repeat later in the draw can still be accepted. One injection-only resolution and one eligible untargeted discussion can each consume another draw. The delegate resolves to `Game::Instance::GetRandNum` at `0x1fe5240`. Even a singleton pool consumes one gameplay draw.
* Regular sessions retain pending or passed discussions with a live, incomplete targeted emergency. Special sessions keep the first occurrence of each target and discussion type, then request preparation. Both snapshot each alive major's favor before signaling readiness.
* The base policy has type −1 and disallows voting. A discussion has type 1 and allows votes in regular and special sessions. `EditPolicy` checks both type and object identity. `FilterDiscussionOptions` probes definitions but retains every raw value, including duplicates and unresolved choices. No calling phase was identified for this method.
* Submitting a discussion vote requires the identity of an entry in the current vector. A detached copy is rejected. Signed discussion votes and nonnegative resolution votes both charge the capped magnitude. The first vote is free. A negative resolution request can consume favor while storing zero. Replacing a vote gives no immediate refund.
* Current and archived resolutions can be queried by index or hash. `GetItemsFromLastSession` lists resolutions only when the regular session is more recent. It includes discussions applied on or after the later session turn and returns empty lists for a tie. Active discussions require a live emergency and a segment outside all three Congress segments.
* All resolution winners are calculated before any application or refunds. Each option sums all 64 slots and tallies votes per target. Equal side totals compare the largest target counts and then the first voter slot. The winning player is the first voter of the selected option even if another voter chose the winning target. Target ties compare spent favor divided by a balance sum, then higher spent favor, lower balance and finally lower index. Each supporter adds the running target cost plus current favor to the balance. Both tie passes read the option-one supporter vector at `0x2c572cc` and `0x2c57932`. These details are from static inspection.
* The losing option gets a full refund, a losing target on the winning option gets half and a matching target can receive an effect-specific percentage. Regular-session discussion members with zero votes default to −1. A discussion passes only with positive total votes and positive member support. Nonpositive slots trigger rejection requests on passage.

## Evidence

The studies identify the turn-121 regular segment and its observed ballot. The original selection inputs, script outputs, legal choices, favor and stream state were not established by that observation. This is a field comparison, not a native replay.

XP2 and C++ both price 2,048 votes at 20,961,280 favor but
allow 2,048 with 20,961,279 favor due to single-precision rounding.

Another 108 rows operate on one private, default-constructed resolution.
After each write or reset the comparison checks the requested slot, all 64
slots and the total. It also checks acceptance for writes, including invalid
slots. Both implementations return −64 after an inactive reset and wrap
the total when adding votes beyond the signed range. This probe bypasses
session submission, favor debits, target selection and winner calculation.

None of the submission paths uses gameplay RNG. The two-draw target session checks the stream count through closing.

## Turn order

World upkeep refreshes the turn and
living major order. It awards favor before selecting the regular or
special phase. Segment flags, the previous segment hash and the world
gameplay random stream feed phase entry. Phase end applies the results
before the next begin signal.

The player turn manager delivers the Congress handler at the activation
signal (+0x9c0), before influence updates, including repeat activations
on the same turn. A host handling its own activation receives the call
first. With the special segment disabled, the first turn
after the minimum interval can generate one reopening notice. On other
turns each unrestricted proposal starting this turn or last turn can
produce a notice. With the segment enabled, availability selects between
two notifications. Regular and special sessions then request a ballot.
The resolution phase reports its own event.
