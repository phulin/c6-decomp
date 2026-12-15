# City production

`GameCore::City::BuildQueue` handles Build requests, ordered production and completion.
It owns an ordered list of items, separate signed Q8
progress vectors indexed by definition within each category, district
building bonuses, shared overflow, deferred salvage and the previous type
hash. Two orders for the same unit share progress even if their formations
differ. A completed front consumes one order at most.

The caller supplies the definition hash, yield and government inputs for
the item being evaluated. The [production effects](#production-effects)
update the queue multipliers and city bonuses. Whole costs can come
from the bound catalog
or an explicit cost in the rules. With unit training bound, the
per-unit multiplier comes from player and city state. For an update, use the current
formation's cost. For a front turn estimate or unit percent, XP2 asks for
the default formation's cost. The `yield_q8` argument is the city's yield
for the production kind. Projects use the ordinary production yield in
turn estimates. `base_q8` is the generic city yield used for overflow.
All quantities ending in `_q8` count 1/256 units. A multiplier of 256
means 1.0. Supply 256 for an inapplicable river multiplier.

## Queue lifetime

`GameCore::City::Placement::Create` binds the owning record, production yield and
catalog sizes before initializing buildings. This follows the call at
`0x2892f0c`, where relocation `0x3b0c858` selects YIELD_PRODUCTION. Supply
building and unit definitions through the founding world and grants,
project count through player lifecycle definitions, and district and
feature definitions through the player or plot catalogs. Standalone
queues can pass the counts directly to `Reset`. It clears orders without
releasing reservations or reporting, zeros progress and carry, restores
site sentinels, resets all production modifiers and keeps the bindings.
The separate founding hook at `0x284de90` does nothing.

XP2 calls `RemoveAllIncompleteBuildings`, `RemoveAll` and `Reset` in that
order from the parent-bound destructor at `0x284d620`. Every building
definition reaches `JustRemoveBuilding`, including rows without a site.
The standalone city manager calls `Simulation::FoundCity::ReleaseBuildQueue` during
explicit slot removal and roster clearing, while the host bindings are
live. The final reset uses existing vector lengths. Ordinary C++ scope
exit only releases storage. Hosts that discard a standalone city directly
must run this hook first if they need its gameplay callbacks.

## Saving and resuming production

`ProductionStream` takes the live map and ordered building, unit, district,
project and feature hashes. Call `Read(input, queue)` on the city's queue.
The [XP2 queue reader](functions/production_stream.tsv) at `0x284c6e0`
resets the catalog vectors and appends the saved orders in order. It keeps
the parent and gameplay callbacks. This bypasses admission, reservation,
placement and new front reports. The pending front check stays clear.
The writer at `0x284c220` emits version 16. The host supplies the rest of
the city, including the buildings, district instances and existing stock
reservations. This component has no direct RNG calls.

* Each node has an outer and inner Build hash. Both are consumed without
  validation. The queue's own `Read` and `Write` methods handle the inner
  record. The separate virtual node stream methods return success without
  consuming or emitting bytes. Version 2 writes the directive, signed queue
  flags, selected definition hash, formation for units, modifier bits and
  two signed 32-bit coordinates. Older nodes leave formation untouched.
  Other type slots are absent from the stream. Unsupported directives omit
  even the selected hash. A missing definition resolves to −1. The existing
  standalone activation guards reject these fronts before spending salvage.
* The arrays carry definition hashes and remap to current indices. Unknown
  rows are consumed and discarded. New definitions retain reset values.
  Construction and zoning use separate signed 16-bit site arrays. The
  previous hash stays raw. Synthetic records exercise queue versions 1
  through 16, including the single shared project multiplier in 5 and 6.
  A truncated stream throws after the fields already read. A write with
  mismatched catalog and vector sizes throws.
* `Simulation::BuildQueue::MoveAssign` transfers the queue state into an already
  bound destination while preserving its pending check. XP2 compares the
  inline allocators by address at `0x2860980`, so distinct queues copy
  their order lists. It moves the separate progress and modifier arrays.
  `Simulation::BuildQueue::PushFront` runs the old front removal hook before copying
  the operation. This differs from ordinary insertion at index zero.
* The [city activation test](city_turn.md) reloads the Granary at 16639
  Q8 progress before round one. It then saves and reloads the external
  Monument order while 1023 Q8 overflow remains. Round two spends this
  once and ends at 2303 Q8 progress. The production, map and RNG inputs
  in that test are synthetic.

After building `check_production_stream`, run the optional archived check
with the supplied artifact directory.

```sh
target/cpp/check_production_stream /home/phulin/c6-re/artifacts
```

The comparison matched all 15 queue records byte for byte. It reads and
rewrites the seven selected or in-progress queues documented below,
checks the Monument after its first increment and compares all seven
completed queues after applying production. The completed queues occupy
8054 bytes each. Each unit order adds 40 bytes and the building and
district orders add 36 each. Catalog order comes from the Granary
snapshot's own hash arrays. The check supplies costs and production
amounts, a Campus site and ordinary building completion state. It covers
only queue state. Unit creation, the rest of each player component, RNG
and project order bytes have no archived comparison here. No engine ran.

## Linux XP2 evidence

I inspected the supplied Linux `libGameCore_XP2.so`, Steam build 15296837,
SHA-256 `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
Addresses below are module-relative. Lists of four addresses follow unit,
building, district and project order.

| Entry or path | RVA | Behavior |
| --- | --- | --- |
| Utilities::ComputeTurnsLeft | `0x2d57990` | A nonpositive rate returns −1 first. Nonpositive remaining work then returns 1. Otherwise take the whole part of the Q8 quotient and add one if its binary32 product with the rate falls short. |
| Utilities::ComputePercentComplete | `0x2d57aa0` | A nonpositive cost returns −1. Multiply progress by 100 in Q8 before dividing by Q8 cost, convert to whole and cap at 100. |
| FixedPointT conversions and arithmetic | `0x1fcdc10`, `0x1fceb70`, `0x1fccdb0`, `0x1fe2170`, `0x1fceae0`, `0x1fe4aa0`, `0x1fceb20`, `0x1fe2590`, `0x1fe55e0` | Whole extraction shifts right arithmetically. Multiply widens, shifts eight and keeps the low word. Division widens, scales by 256 and truncates toward zero before narrowing. |
| Current type, formation and production kind | `0x2854cd0`, `0x284e3e0`, `0x2854ca0`, `0x2854d00`, `0x2854d30`, `0x284dff0` | Only the front can match. The production kind for yield selection falls back to all ones for projects and empty queues. |
| NumEntries and IsBuildingQueued | `0x285a4b0`, `0x285a530`, `0x285a5b0`, `0x285a630`, `0x285c210` | Match category and index across the queue. |
| Current progress, required cost and previous hash | `0x284f760`, `0x284f800`, `0x2854b20` | Current progress preserves fractions and excludes overflow. Required unit cost uses the order's formation. The last completed hash is separate. |
| GetProgress and HasProductionProgress | `0x2855c90`, `0x2855c70`, `0x2855cb0`, `0x2855cd0` and `0x2858620`, `0x2855db0`, `0x2858670`, `0x28586c0` | Return whole progress or test raw progress greater than zero. The latter checks bounds. |
| GetPercentComplete | `0x2855b20`, `0x2853260`, `0x28535a0`, `0x2854730` | Include shared overflow even on a query for another item. |
| Building and district percent setters | `0x28547f0`, `0x2854a60` | Multiply signed whole cost and percent in 32 bits, divide by 100 and then convert to Q8. District cost comes from the existing district when present, otherwise the player's district cost. |
| Add, remove and total district building modifiers | `0x2855980`, `0x28559a0`, `0x28528c0` | Append duplicates, erase only the first exact match and convert each matching percentage to Q8 separately before summing with 1.0. |
| GetTurnsLeft | `0x2854d60`, `0x2854e80`, `0x2854f50`, `0x2855160`, `0x28552f0` | Include overflow. Units and buildings add the adjustment to their multiplier. Districts multiply by a nonzero adjustment. Projects apply a second multiplier of one plus the adjustment. |
| DoTurnActivate, DoBuilds, AddSalvageProgress and ClearOverflow | `0x285e1b0`, `0x284dea0`, `0x2850f40`, `0x2850fc0` | Transfer deferred salvage to overflow and clear salvage before the build. Active owners receive salvage immediately. Invalid owners receive nothing. |
| AddProgress and FinishProgress | `0x284e030`, `0x284e390`, `0x2850fd0` | An idle queue can bank generic yield. Otherwise add old overflow to the selected yield before modification. Finish submits the difference through normal progress processing. |
| Update progress | `0x284f8c0`, `0x284ff30`, `0x28504d0`, `0x28507e0` | Combine multipliers before applying them to production. Government bonuses apply here. The estimate paths scale the yield in stages and can round differently. |
| Check completion | `0x2858a00`, `0x2858e80`, `0x2859020`, `0x2859360` | Ordinary successful completion clears that type's progress, removes the front and records its hash in category-specific order. District progress removal depends on the zoned plot and any other repair target. Project defense repair uses remaining damage. |

The overflow calculation at `0x284e1e5` uses the remaining cost measured
**before** this update, floored at zero. When overflow is enabled and the
generic amount covers that remainder, the new overflow is the smaller
incoming amount less the remainder, floored at zero. Previous overflow
and production bonuses can complete the item without generating any new
overflow.

`DoBuilds` queries the current kind at `0x284ded4` and kind zero at
`0x284deed`. It clears all project yields and resets the project type to
all ones before reading both attribute values and applying progress.
Bind these operations through `BuildYields`. The resolved Q8 overload
assumes the caller has no pending project state. The generic yield also
includes its own modifiers, which can affect the overflow cap.

## Production effects

The [function records](functions/production_modifiers.tsv) cover the queue
accessors, production factors, flat city bonuses and effect handlers. Both
`GetQueue` overloads return references to the same ordered storage.
`IsEmpty` checks its size even when the front has an invalid definition
index. Direct storage edits bypass order hooks.

Use `Simulation::ProductionModifiers::Arguments` with the values returned by the
argument processor. Supply resolved definition indices, signed Q8 amounts
and the original domain and promotion names. A scalar amount defaults to
zero. List arguments retain order and duplicates up to 32 entries each.
The caller decides when to initialize, apply and remove each effect.
Automatic registration, requirement evaluation and dispatch are external.

### Multiplier ownership and order

* The nine queue scalars at native offsets `0x308` through `0x328` start
  at 256 Q8, as seen in Reset at `0x284cf0f`. Size the building, district,
  project and both feature multiplier vectors with 256 per definition.
  A unit's city contribution starts at zero and its player factor at 256.
  The city stores whole bonus amounts separately in `CityYields`.
* Each change converts its signed percentage through binary32 times
  0.01 and then to Q8. Apply and removal round separately. For example,
  adding 10 percent and removing it changes 256 to 281 to 255. A project
  index of −1 skips the write at `0x241fa8d`. Other indexed changes need
  valid vectors and use checked access in the standalone model.
* `AddProductionSpecificYield` at `0x28965a0` adds the flat amount for a
  unit, building or district and rounds that category's multiplier to a
  whole percentage. The generic yield used for overflow gets neither.
  The queue then applies the item multiplier during estimates and progress.
  The all-building effect defaults to including wonders. An explicit false
  selects a separate non-wonder factor in the queue progress and estimate
  paths. The wonder-only multiplier uses its own slot.
* The building factor vector takes precedence over the supplied item
  factor when initialized. A project that grants a building reads that
  same vector at `0x2854711`. An empty vector leaves the project factor
  unchanged. An unbound order can still supply resolved plot factors.
  Bind the district manager's map, city center and river crossing query for
  both building and district city-edge checks. The building path at
  `0x28527b0` requires a factor above one, adjacent plots and a crossing
  from the center toward the saved construction site. A wonder instead
  uses its river status and neighboring feature factors.

### Target selection

* `AdjustBuildingProduction` scans each specified prerequisite district
  before visiting explicit building types through player replacement.
  Overlapping targets stack. `AdjustDistrictBuildingProduction` instead
  appends a district and amount pair. Removal erases the first exact match.
* `AdjustDistrictProduction` replaces its own district index on both
  calls, including when replacement produces −1. For the all-district
  scan, `NotSpecialty` skips population-requiring rows during application
  at `0x2344b19`. Removal skips the opposite group at `0x2344bb9`.
  District and project scans treat `present = false` as a null definition.
  The space race effect additionally requires the space race flag.
* Era ranges default to the chronology of the first and last collection
  entries. Each present civic and technology prerequisite must fall within
  the inclusive range. The military effect excludes missing formation
  classes and class 2. A null promotion name bypasses its class filter.
  The promotion and era effect requires an exact name. Its manager call
  through vtable slot `+0xd8` resolves at relocation `0x3ab3218` to
  `GetEra` at `0x26afa70`. Without a usable prerequisite it returns the
  starting chronology, or −1 without a context. Otherwise it returns the
  collection index of the later prerequisite, with technology winning ties.
* `AdjustUnitProduction` uses the city interface before the player interface.
  A present but null city fails even if the player is available. At least
  one amount is required. The unit's original position selects the amount
  even if preceding replacements failed. Beyond the last amount the first
  amount applies again. Supply the unit training binding for its live
  replacement table and player, or bind its replacement callback.

### Placement, bans and production grants

* `AdjustCityExtraDistricts` changes the city population allowance.
  `AdjustValidFeaturesDistricts` appends a district and feature pair.
  Removal drops every matching pair. `AdjustDistrictPrereq` installs an
  alternate civic and then an alternate technology when present.
  These overrides survive removal.
* `PlayerDistrictCreateUnit` replaces its own unit index through the live
  owner before registering the unit hash. Missing replacements skip the
  append. Removal uses the district alone. `PlayerDistrictCreateYield`
  requires a nonzero whole amount and a yield index other than −1. The
  placement manager uses the improvement being replaced and the site's
  appeal. Both effects return false on apply and remove, including after
  writing to the player.
* `AdjustPlayerBanCityProduction` selects the first available target in
  building, district and project order. `BanDistrictBuildings` switches
  the district case to its dependent buildings. Supply the same city
  rules, roster and production managers used for admission and removal.
  Without a project ban callback the queue looks up its owner's city
  rules through the bound transfer world.
* `PlayerUnitBuildDisabled` sets the original unit's boolean. A single
  removal re-enables it. The favored unit yield effect writes the yield
  before adding the percentage. Removal clears the yield and adds the
  negated percentage, preserving separate Q8 rounding. Project and
  wonder contribution effects update `Simulation::ProductionCommands::Player`.
* `GrantProductionInCity` truncates Amount by arithmetic shift, then
  restores whole units to Q8. At `0x236c717` XP2 converts KeepOverflow
  to a second Q8 amount of zero or one whole production, default one.
  It passes true for the overflow flag at `0x236c726`. An idle city
  banks only this second amount. An active order receives the grant,
  with that second amount limiting new carry. Supply the current
  `ProductionRules`. Apply returns true regardless of completion.

The Granary capture's read-only gameplay catalog has 109 buildings, 116
units, 28 districts, 34 projects and 31 features. Its Medieval production
grant specifies 215 and KeepOverflow zero. The Public Transport rule
specifies 100 gold per appeal on replacing a Farm with a Neighborhood.
The charge modifiers specify 2 for projects and 15 for wonders.
`tests/GameEffects/Effects/Production.cpp` uses these inputs in synthetic scenarios.
The archived rows establish the arguments only. Handler behavior and
queue lifetime come from disassembly. No engine ran, and these tests
do not cover RNG use by external subscribers.

### Extra units and completion yields

`AdjustExtraUnitCopy` uses the supplied unit index directly. City and
player amounts stack. Both copy effects select the city interface first,
including a failure when that interface has no city. The attach, detach
and update hooks of both effects and `AdjustUnitProduction` do nothing.
Their remove handlers subtract the original whole amounts.

For a tag effect bind `UnitTraining::tags`. Supply sorted type names and
tag names, unsigned hash to type index pairs sorted by hash, and type to
tag index pairs grouped by type. At `0x28588f0` the city checks each unit
definition by name. At `0x2ba60b0` the owner checks each by hash. Duplicate
hashes select the first type. Both paths write the unit collection index.
They repeat the lookup on removal. The city ignores an out-of-range scalar
unit index. The owner scalar path and both tag paths need sized arrays.
They use checked access here for XP2's unchecked writes.

Bind a city's `CompletionYields` to its training and each building
completion to edit the rates shared by ongoing orders. The effects use
`UnitProductionPercent` and `BuildingProductionPercent` in signed Q8,
with yield index zero by default. `IncludeWonder` defaults to true and
updates the separate wonder rates after the ordinary building rates.
The existing wonder binding requires a valid yield index. Without the
shared rates the queue still reads its supplied percentage spans.

`CheckCopyTraining` in `tests/GameCore/City/Training.cpp` combines a city tag effect
with a player effect and removes the latter during the first creation
signal. The live roster receives two units. Both pay out the production
yield and each increments construction statistics. Gameplay and map RNG
counters stay unchanged in this synthetic case.

### Free buildings

All three effects return false after applying the grant and have no
removal action. Inspect building state and queue changes to see the
result. Named grants check construction at the center, use player
replacements and let placement choose the site. `GrantFreeBuilding`
passes `IgnorePrereqs` to the civic and building checks, defaulting to
true, and leaves the technology check enabled. `GrantFreeBuildingIgnore`
skips all three checks and salvages queued progress into overflow.

`GrantFreeCheapestBuilding` at `0x236a4c0` makes one pass per grant.
It skips existing buildings, including pillaged ones, and earlier picks.
After checking construction it separately requires each named civic and
technology in that order. Supply raw prerequisite names and collection
hashes to model unresolved names and duplicate hashes. The first match
wins. The live civic catalog can supply its own hashes. With resolved
indices alone the grant checks those indices directly. The owner can
use the live research managers or the construction callbacks.

A building must have both instance limits equal to −1 and cannot be a
wonder. The lowest unadjusted `BuildingCompletion::definition_cost` wins,
with collection order breaking ties. Any negative best cost still counts
as unset. Empty passes record −1. Only after all passes does XP2 create
each valid pick at the center with 100 percent completion, no replacement
and no salvage. A failed placement consumes its pick. An earlier creation
cannot unlock another building for the same batch.

### Evidence

I checked the pinned Linux XP2 instructions and read the Granary capture
under `c6-re/artifacts/linux-granary-growth/native-1`. In the read-only
`rules/gameplay.sqlite`, the two Ikkil district and wonder effects specify
50 percent for feature hash `0x1ddfb95a`. The queue writer at `0x284c220`
places the nine scalar factors before the two hash-indexed feature arrays.
In `action/granary-round-1/after-player-0-0.bin` those scalars begin at
byte 7213 and all equal 256. Arrays at 7249 and 7501 each contain 31 rows.
Only feature 27 differs from 256, with value 384 at bytes 7473 and 7725.
The same values occur at 7565 and 7817 in `action/before-player-0-0.bin`.

`CheckRecordedGranaryFactors` reproduces the nine scalars and both arrays
from supplied effect inputs. This checks the saved values only. The capture
does not isolate either apply or removal. Other cases use synthetic
definitions and disassembly-derived results, including two activations with
a prevalidated building. The same read-only rules catalog supplies
one extra Scythian Horse Archer, one extra unit for the light cavalry
tag and an amount of one for the non-capital cheapest building trait.
These are argument checks only. Copy and building grant behavior comes
from the pinned disassembly and synthetic tests. No engine ran.
The handlers have no direct RNG calls. Callback effects and any draws
they make remain outside these checks.

## Build requests and admission

The [city records](functions/cities.tsv) list individual entries and tests.
I used the Linux XP2 instruction stream, the local inventory of calls and the
archived Linux fixtures below. No original engine process ran for this work.

Bind `GameCore::City::Operations::Manager` to the city's owner and the current `Processor`.
Use the queue owned by `GameCore::City::Instance`, also referenced by
`CityTurnState`. Supply the pause flag and the four initialized catalogs.
A standalone `CityBuildOperation` assumes the stock runtime type zero for
the six direct constructors. Use `manager.build` for live lookup.

### Registration and decoding

The manager vtable at `0x3aba740` identifies the indirect calls.
`Initialize` at `0x2822cd0` first runs `Uninitialize`, reserves one slot,
registers aliases and calls the empty `RegisterOperations`. The stock
component sequence at `0x2d77dae` and `0x2d77db3` registers base Build
then XP2 Build. Both use hash `0x2c0f4a46`. Registration at `0x2823110`
replaces a matching handler in place, so the XP2 handler keeps ID zero.
An unknown hash resolves to −1. The reverse lookup at `0x2822e90` tries
an unsigned index before accepting the input itself as a registered hash.
The local manager constructor runs initialization and both registrations.
The manager owns its handlers. Only the two stock Build handlers have
gameplay dispatch. At `0x2823200` the manager registers 34 parameter
aliases with `GameCore::Utilities::RegisterAlias` at `0x2d57c60`.
The shared map preserves registration order for each key and ignores
duplicates when a manager initializes again. The map at `0x3c07968`
outlives the manager. `Uninitialize` at `0x2822d10` frees the handlers
and clears the handler and type collections. Hotseat initializes a manager
per capital before sending orders. All capitals share the alias map.

City purchase commands use direct keys. GNU objdump shows calls through
slot `0x60` in the command base handler at `0x2819380`, purchase reader
at `0x2820860` and coordinate reader at `0x2d51d80`. The command adapter
still accepts scalar words. The production operation and queue map readers
call the alias-aware utility described below.

`MakeRequest` at `0x2823020` writes the resolved runtime ID even on failure.
Build's map overload at `0x2821cb0` then reads the base flags, replaces the
shared parameter block and reads modifiers and insertion mode. Request
copies share that block until replacement. The queue holds a decoded value.
Missing required indices leave earlier writes intact. Modes 5–7 select
subtype 7, swap selects 8 and move selects 9. Mode 8 still needs a target.
The six direct constructors preserve the insertion fields. A fresh request
appends with both indices set to −1.

Build requests and queue reads use `Data::TypedVariantMap`.
`GameCore::Utilities::FindVariant` at `0x2d57b70` prefers a direct field,
including a zero value, then checks the aliases from `GetAliasArray` in
registration order. Build chooses the first present target key in building,
unit, district, project and generic order. An invalid explicit target fails
immediately. Generic lookup tries buildings and units only. A failed unit
lookup jumps to failure at `0x2821f9e`. Supply both coordinates for a plot.
Missing or unresolvable coordinates produce plot −1 locally. When a
coordinate pair is supplied the decoded block retains it alongside the
plot index. Checks cover integer parameters.

`CopyFromOperationNode` at `0x284ddd0` copies the subtype, all four type
slots, formation, modifiers and location into the order. The decoded
block represents the subtype by its selected production kind. A typed
getter can still read an inactive slot. Current production first tests
the subtype. The copy runs after clearing a replacement queue and before
insertion. Removal modes bypass it. Later edits to shared request
parameters leave the stored order unchanged.

### Admission and dispatch

1. Both `CanProduce` paths reject delayed death before validation. At
   `0x285d8a0` lookup stops at the first matching building, unit, district
   or project, even if admission fails. Each collection tries a direct index
   before a hash. The building and district constructors receive the plot.
   At `0x285dae0` only a definition in the request's own category qualifies.
   The switch at `0x2f20138` excludes queue edits. Both paths forward the
   preview flag and diagnostic map to the manager.
2. Manager CanStart at `0x2822f60` blocks an active owner when the phase
   disallows strategic commands. Inactive owners skip this check. Pause
   blocks human owners. Preview bypasses both restrictions. Manager Add
   at `0x2822f10` always checks in execution mode without diagnostics, then
   looks the handler up again before Start. Its separate insertion argument
   is unused. Invalid runtime IDs and missing parameters fail safely here.
3. XP2 Build CanStart at `0x28244f0` and Start at `0x28243c0` both require
   parameters. The jump tables at `0x2f19168` and `0x2f19140` dispatch
   subtypes 0–3 to training, construction, zoning and projects. Subtypes
   7–9 pass both checks directly for edits. Others fail. XP2 CanStart
   checks the requested formation, then the player's production yield ban
   outside preview except for formation class 2. Base CanStart and both
   Start handlers check formation zero and omit the ban. The queue keeps
   the original formation for its own front check.
4. Start sends the request mode, destination and source to the queue.
   The simulator exposes the resulting insertion status through Start
   and Manager Add for tests. Native early returns do not establish a
   general boolean contract for those entries. A false result after
   insertion may still leave changes to the queue or reservations.

`ProductionDiagnostics` keeps the failure vector under `0x87150719`.
`AddString` at `0x2d4c7f0` appends and leaves a nonvector field alone.
The model retains localization keys and integer arguments, including
definition indices for names and resource icons. Bind `to_utf8` for
localized strings. The conversion receives a copy after the vector
lookup succeeds and before insertion.
CanTrain writes true under `0x3652555a` and `0x5b6ee26b` for available
corps and armies before the final formation test. An XP2 ban appends
its failure after those writes. District research checks append both
missing prerequisites in technology then civic order. District and wonder
placement return removal warnings and ordered lists of sites. The separate
[city command manager](purchase.md) handles purchases.

### Insertion and removal

Queue Add at `0x28525e0` unpacks the same three fields directly. Its
callee at `0x285a7c0` uses the following modes. The ordered vector holds
one decoded production item per node, its formation and its plot.

| Mode | Effect |
| --- | --- |
| 1 | Clear with reservation release, then append. |
| 2, 3 | Push front, append respectively. |
| 4 | Insert at a signed index clamped to [0, size]. |
| 5, 6, 7 | Remove front, back or indexed entry through `0x285aad0`. |
| 9, 10 | Swap or move source to destination. Reject equal or out-of-range indices. |
| 11 | Replace the clamped entry, appending at size. |
| Other | No insertion. Run the common reporting or front-check path. |

An empty queue clears the previous hash before even a failing swap. Direct
front insertion skips reservation release. Replacement, movement and swaps
that touch slot zero call the removal hook first. An affected front runs
the recursive pending check. Other edits report the destination index.
Removing the only order clears the queue and checks for a new decision.
With multiple orders, back removal reports the old size, and indexed removal
caps at the last slot. A negative index leaves the entries intact and still
reports. Add returns true for removal modes even on an empty queue.

### Building admission and activation

Bind `QueueEffects::buildings` to a catalog with per-definition rules and
completion bindings. Use the same city building records and stockpile for
placement and progress. The inner CanConstruct at `0x284e410` builds a set
of results including missing technology and civic. The public check at
`0x2855e60` reads individual fields. An ordinary new building can pass that
check without its technology even when the inner call failed. Preview and
the saved-site path test the missing technology and civic fields. A missing
required district blocks both. The separate adjacent district field is
diagnostic. A complete adjacent district can still block construction
through pillage, fallout or enemy occupation.

Bind a shared `PlayerBuildingProduction` and its city queues in player order.
`SetCanEverConstruct` at `0x2a57e70` starts with effect-only exclusions
and the start-era comparison at `0x2b2bc40`. Civilization and configured
leader traits can enable a unique building and redirect its base buildings.
Explicit replacements run last. `CanEverConstruct` at `0x1fe29e0` checks
for a self mapping. Prerequisites and exclusions use the replacement even
when the requested building does not. Production bans stack. Adding a
building ban cancels matching orders in cities producing it at the front
and triggers another active production check. A district ban only changes
the ban list.

The player limit counts completed buildings, including pillaged ones, and
other active fronts. The world limit starts from the shared `BuildingStats`
and counts each other owned city once if it has a matching front or saved
construction plot. Explicit count callbacks override these completed totals.

A prerequisite with positive outer defense HP must exist. Damage to the
outer defenses of any complete district blocks an upgrade. The repair project
uses the latest damage turn across complete districts at `0x2871e30`.
After the wall repair message, the public check appends the building and
remaining turns if the cooldown has yet to expire. The upgrade remains
blocked while defenses are damaged. District occupation writes the same
result byte as saved-site occupation at offset `0x29`. The wrapper tests
this after missing building prerequisites at `0x285623b`.
A pillaged building instead checks its own location first, then the original
and replacement district. A missing repair district can leave the inner
return true while preventing selection. A usable saved construction plot
returns early. A flooded, pillaged, contaminated or occupied plot sets its
failure field and continues through ordinary admission.

The new front at `0x285ada0` uses the inner queued check. Failure pops the
entry. Otherwise the queue examines unreserved owned stock for each start
cost, even on resumed construction. Shortage pops the front and continues
the loop. Sufficient stock is reserved without speed adjustment. Ordinary
placement returns the PreCreateBuilding result. A failure there alone does
not pop the order. The major-player release path at `0x285a1a0` skips a
positive saved balance. Before applying production, `0x284e030` rechecks
the building, pops a rejected order, calls CheckProduction and reads the
front again. If empty it can bank generic yield and request a decision a
second time. Bind `rules_for` when rejection could reveal an unbound order.

The city and game bindings read the owner's live research, culture,
government and religion when the corresponding graph nodes are present.
Supplied research callbacks cover production contexts without those nodes.
Supply tier sorting and each religion's enabled building list. The majority
enables religious buildings and the founder check uses the owner's religion
separately. The city river and six adjacent terrains come from the plot rules.
Flood Barriers enumerate the owning city's
coastal lowlands at `0x2dee1e0`. The callback at `0x285e3e0` rechecks the
full city ID and accepts flooded tiles until submergence.

Ordinary placement uses live districts when bound and accepts a supplied
plot list otherwise. [Wonder placement](wonders.md)
supplies the map, city and game bindings when present. Bind defense damage,
climate, fallout and enemy occupation where applicable. The public query
reports district, prerequisite building and stock failures through the
diagnostic map. The eligibility cases use synthetic state and
the pinned Linux disassembly. They draw no RNG directly. Callback effects and
RNG lie outside the comparison.

### Admission evidence

* In `c6-re/artifacts/linux-granary-selection/native-2/action`, the
  `granary-selection-prerequisites.json` and `granary-selection-result.json`
  observations show the public check passing both before and after Pottery,
  the inner check changing from false to true and one successful Add after
  Pottery with no progress seeded. `CheckRecordedGranary` starts from a
  local founding record and checks these fields, then follows the separate
  growth fixture below. The pre-Pottery insertion failure is a synthetic
  regression based on the disassembly.
* `CheckRecordedCampus` now checks the original CanZone result for (19, 11)
  in the archived `city-batch.jsonl`, inserts a district request and checks
  selection and completion. The builder supplies the district instance.
  The captured fixtures call the queue's request overload directly. Manager
  admission, edit modes, resource changes and rejected operations have
  synthetic tests only. The extra CanProduce and typed request checks use
  the same archived inputs. These captures have no manager-level output
  to compare. The new paths draw no RNG directly. Callback RNG remains
  outside this comparison.

## Queries by hash

The [queue records](functions/queue_query.tsv) cover the five HashID
overloads. Each walks building, unit, district and project definitions in
that order, accepting the first match. Within each collection a direct
unsigned index wins over a hash. The simulator shares this lookup with
`ProductionHashToOrderType` at `0x285de50`. Its two optional outputs remain
untouched on failure. The native overloads each contain the search.

* `NumEntries` at `0x285a6b0` and `GetPercentComplete` at `0x2855a10` first
  reject values through `0x7ff` using `IsHash`. They return zero for those
  values and for missing definitions. Percent uses formation zero for
  units and includes overflow.
* `GetProgress` at `0x2855b80` and `HasProductionProgress` at `0x285dd60`
  accept direct indices. The first returns whole stored production,
  the second tests raw Q8 positivity. Both ignore overflow. A missing
  definition returns zero or false.
* `GetTurnsLeft` at `0x285dc00` accepts direct indices and returns −1 for
  an unknown key. Pass the city's live `CityYields`. It selects the matching
  production kind for buildings, units and districts. Projects read ordinary
  production, which can depend on the queue's current front. Only units use
  the supplied formation. All four calls use zero adjustment.

## Building costs

Bind `BuildingProduction::costs` to `BuildingCosts` with the game
configuration, production rates in StartEra order and removal row counts
in feature order. Supply the definition cost and speed in the building's
completion binding. Keep `ProductionRules::cost` as the resolved cost for
queues without this binding. The queue uses derived costs for percent,
time, required production, completion and overflow. Building and wonder
charge commands use the same cost at `0x2d7ed69` and `0x2d9256f`.

1. `GetBuildingProductionCost` at `0x2854870` returns −1 for a missing
   definition. `GetProductionRate` at `0x2b2bed0` resolves the configured
   era in the Era collection and uses that index to search StartEra.
   A missing row gives 1. The Q8 factor is (100 − rate) / 100.
2. Supply the matching Building_XP2 multipliers on the definition.
   When both are positive, multiply the base cost by
   `GetFloodBarrierCostMultiplier` at `0x296c4c0` before adjusting speed.
   This multiplies the lowland count by both multipliers and by one plus
   the latest sea-level severity. Each product retains the low 32 bits.
   The visitor at `0x2972c50` rechecks the owning city and type. Submerged
   lowlands still count toward cost even though they fail the construction
   site test. The caller supplies the city, plot rules and climate manager.
3. Apply whole game speed adjustment, then multiply by the Q8 era factor
   and take the arithmetic whole part. There is no minimum. A feature
   with zero removal rows adds half the normal formation Builder cost,
   truncated toward zero. A missing Builder adds nothing. The resource
   argument is unused.

`CheckRecordedGranary` derives 65 from the base cost at Standard speed
with a zero era rate. The archived setup in
`linux-granary-growth/native-1/action/setup-turn0/granary-turn-setup.json`
reports 16639 Q8 entered and one Q8 remaining. The local checks of whole
progress and percentage use those raw inputs. The hash dispatch, climate
pricing and alternative speeds use synthetic inputs and pinned Linux
disassembly. No live engine comparison ran.

## Required production

[GetCurrentBuildProgressRequired](functions/queue_query.tsv) returns the
front order's whole cost. Empty queues and kinds outside 0–3 return zero
without consulting a cost query. The jump table at `0x2f200d0` selects
one of four calls. Units pass their queued formation. Buildings and
districts pass feature −1. Neither cost callee reads the resource argument
in this build (`0x2854870`, `0x2855510`). Projects pass only their index.
The query forwards the signed result without subtracting progress or carry.

The queue reads each cost from its bound unit, building, district or project
production manager. A missing manager for a queued kind is a binding error.
`CheckRequiredProgress` checks the four dispatch paths against bound manager
state. Its Monument and Campus costs match the `required(queue)` observations
in the archived city batches below. These are unit tests, with no live engine
comparison or cost derivation.

## Ordinary building completion

Pass a borrowed `BuildingCompletion` to the queue update to connect it to
the city's `GameCore::City::Buildings` and optionally game-wide `BuildingStats`. Omitting
the argument retains the isolated queue accounting path. Size the building
records, construction plots and progress by building definition and initialize
unused construction plots to −1. Placement legality is an input.
When a map is bound, completion converts the resolved plot back to coordinates.
The setter at `0x2864270` rejects invalid coordinates, looks up the plot
with the map's wrapping rules and passes a successful lookup to the integer
setter. Unbound queues accept a resolved index directly.

The [per-function table](functions/building_completion.tsv) lists the direct
tests and RVAs. The Linux XP2 call sites in `edges.tsv` and disassembly show
the following sequence.

1. `CheckIfBuildingFinished` at `0x2858e80` resets the finished flag. A building
   node reads the whole cost of the current front. The passed node provides
   the building index for the definition, raw progress and hash. An unknown
   definition leaves the old status progress unchanged. A queue without a
   catalog uses the progress vector extent instead. The status preserves
   excess Q8. Meeting cost pops the front and sets the previous hash.
2. Pillaged buildings call [SetPillaged](pillage.md) at `0x2864ba0`.
   On an existing plot this clears the flag and sets progress to 100 percent
   at `0x2864dbd`, querying the repaired building’s cost again. The pillage
   callbacks see this temporary balance before repair clears the construction
   plot, updates the era and resets progress. A repair skips the creation
   bonuses and statistics, so it needs no yield sink.
3. Otherwise plot −1 skips creation. `PostCreateBuilding` at `0x2859570`
   falls back to the stored plot for an invalid direct argument. For ordinary
   buildings the loop at `0x2859744` grants positive completion percentages
   in yield definition order. `GetYieldPerBuildingComplete` at `0x2860280`
   reads the supplied city percentage list with a shared fallback for
   invalid indices. A caller-supplied player yield sink receives
   Q8 amounts. The definition cost goes through whole speed adjustment
   (`0x2be38b0`) before `ScaleByPercentage` (`0x1fe7310`) divides the widened
   Q8 product by 25600. These one-time grants are independent of recurring
   building food or housing. Supply the unmodified definition cost when
   using grants. The sink must return normally.
4. Creation stores the building location, stamps the game era and clears
   the construction plot in that order. All three fields use signed 16-bit
   storage. The game construction signal at `0x2859a7b` reaches the statistics
   listener at `0x2a1be80`. Its index list shares one fallback count across
   invalid indices (`0x2a1c600`, `0x28bcfd0`). A negative plot, building −1
   or false construction flag suppresses the increment.
5. In all three completion cases the queue clears progress and marks the
   status finished. Overflow is calculated afterward by `AddProgress`.

The integer setter at `0x2863f50` returns on an invalid index or an unchanged
signed 16-bit location. It writes the new location first. For a plot other
than −1, a capital building calls the founding world's `SetAsCapital`, then
the bound relics manager adds any Great Work slots. Bind `great_works`
and `slot_rules` together. For a building with `requires_placement`, the
wonder manager clears an old matching wonder before placing the new one.
Passing −1 to this setter alone leaves capital status and slots intact.
The coordinate and integer forms accept the same optional building context.
The queue forwards its context during completion. A standalone unbound
setter changes only the local record.

### City rules and defenses

The Linux city strike setup in `c6-re/tools/linux/small_fixture_city_strike.py`
uses `CreateBuilding` at `0x285bea0` to complete walls. The ordered effects
below come from the pinned Linux XP2 instruction stream. I used the Cities
vtable entries at `0x3ae2988`, `0x3ae2990` and `0x3ae2998` to identify the
construction progress, completion and post-completion handlers.

* After the grants, `0x2859833` reads outer defense **strength**. A positive
  value and a district at the site trigger an attack eligibility check
  before placement. Bind `BuildingProduction::defenses` to the city defense
  inputs and use the same district combat ID and damage storage for the
  queue and city. The live city supplies `turn.combat`, with `combat` as
  a standalone alternative.
* After location, era and construction plot changes, city rules at
  `0x2bd4580` register a nuclear reactor at its stored location, query
  the culture bomb trigger and apply the trigger at the supplied site.
  The trigger returns an optional flag. An engaged false flag still
  causes a bomb. For both buildings and districts, call
  [CultureBomb::BindConstruction](builder.md#culture-bombs) to use the
  owning player's triggers. Bind the fallout manager on the wonder world or through
  the pillage context. Next come Flood Barrier, bridge, canal and
  [wonder effects](wonders.md).
* For a Flood Barrier, the lowland progress visitor at `0x2bd7250` skips
  submerged sites. Completion first clears existing floods for the owned
  city through `0x2defd80` and `0x2df1d10`. A second pass at `0x2bd7510`
  sets protection on unsubmerged sites and reports 100 percent with the
  startup event. Bind the climate map and its city list. `SetProtected`
  at `0x2dee980` writes only changes and suppresses reports during generation.
  Removal and cancellation call the Cities vtable slot at `0x3ae29a0`.
  The removal rule at `0x2bd51a0` visits every owned lowland. Its visitor at
  `0x2bd77e0` clears protection, then reports `0x7c6d0e38` for each tile,
  including submerged and previously unprotected tiles. Shutdown suppresses
  these coastal reports. The sea-level event protection query remains external.
* A 100 percent report precedes the [appeal update](appeal.md) at
  `0x2859971`. Only a transition from unable to able to attack calls
  `GameCore::District::Combat::Restore` at `0x2859999`. A wall upgrade that leaves
  attacks enabled preserves the district’s remaining attacks.
* The local reveal state is reported when nonzero and enabled. The
  completion report `0x3182bc8e` precedes the game signal at `0x2859a7b`
  and player signal at `0x2859aa9`. The game signal uses the current stored
  location. The player signal takes the city ID. The last city rule call
  at `0x2859ae9` can award wonder envoys. Bind the optional subscribers on
  `BuildingWork`. Additional game listeners run after the statistics write
  in this model. Their relative order in the original remains unverified.

`CheckBuildingDefense` and the new [wonder tests](../tests/GameCore/City/BuildQueue/Wonders.cpp)
use synthetic state and disassembly-derived expectations. No engine ran.
Ordinary completion makes no direct draw. Wonder free plots can invoke
the city’s gameplay RNG.

## Unit eligibility

Build, purchase and queue updates now use the same `CanTrain` at
`0x2851040`. The inputs mirror the native call sites at `0x282457e`,
`0x27050cd`, `0x285ac40` and `0x284f98b`. The local interface distinguishes
a queued order from a purchase so the optional execution callback can
identify the caller. Both set the same final stock bypass in XP2.

* `SetCanEverTrain` at `0x2ba2a30` resets the player's build table and visits
  definitions in order. Bind the civilization level, founding permission,
  civilization traits and leader traits in inheritance order. A free pass
  writes the unit itself even over an earlier replacement and skips its
  own replacement writes. Other rows keep an existing replacement. A
  matching trait or Barbarian permission can restore a trait unit after
  a negative level property. Enabled trait units overwrite the listed
  base rows. Supply both reference directions in catalog order. With
  `UnitTraining::creation` bound this writes the grant player's own
  `build_units` table. An empty standalone table assumes identity.
* Eligibility first checks death, the player's table and disabled flag,
  domain, major-only status, technology and civic. Only a sea domain needs
  a completed military district or a valid city domain mask. The live
  binding reads the grant player's technology and civic graphs. Query
  callbacks apply only when no live creation binding is present. Obsolescence
  at `0x2bf4560` accepts any known
  mandatory technology, mandatory civic, ordinary technology or ordinary
  civic, in that order.
* At `0x2851204` the queue scans **every** upgrade row. For each upgrade
  `0x2bf4650` tests the first replacement allowed by the player's table.
  Missing research on that replacement ends this search with −1. The
  queue then evaluates the original upgrade. A major owner cannot train
  the old unit when the selected target has its research, passes
  `CanEverTrain` and either needs no stock, has a waiver or can afford its
  formation cost in unreserved owned stock. This check also runs during
  preview, purchase and revalidation with saved progress. The separate
  recursive upgrade selection for a rejected order uses the player's
  build table and the first non-null upgrade link.
* At least one prerequisite building must be intact if any rows exist.
  A support count of −1 bypasses slot checks. Otherwise the building must
  support more units than the roster holds of this type with this home
  city, and a building with Great Work slots needs a vacant one. Bind
  `UnitTraining::great_works` for slot checks. Building records can also
  come from the queue's building completion catalog or an explicit view.
* Heroes pass preview and the diagnostic map to the supplied manager.
  Units enabled by religion need an enabling majority.
  With all follower beliefs, XP2 instead requires at
  least one enabling religion and positive followers of **each** enabling
  religion. Religious strength and inquisition add independent checks.
  Spy capacity includes off-map spies. Both spy and trader counts use
  non-levied standard units and current production in other cities. Bind
  the placement roster and its statistics city list to include these.
* Preview returns after spies at `0x285176c`. The separate prerequisite
  bypass also returns here, skipping the base research, obsolescence
  rejection and building requirements earlier. Execution then checks
  traders, districts, population, strategic resources and formations.
  Free Cities reject traders silently before the capacity query.
  A prerequisite district needs the exact completed type. A usable
  required air district must have more slots than paired children.
  Without a required district, combat units test each completed matching
  military district together with the city center. The inland naval
  branch can reject on the district alone. With no matching site the
  center contributes damage and fallout only. At `0x2851eb7` build charges
  permit fallout, and the damage rejection applies only without fallout.
  Charges suppress center fallback messages even when damage still
  blocks training. Required districts and matching military districts
  report damage, fallout and occupation in order, including on a bypass.
* A population cost can raise the minimum even if consumption is waived.
  The stock check at `0x2851fe4` uses unreserved owned stock for a new
  order with no positive progress. Units without positive melee combat
  accept only formation −1 or 0. For combat units XP2 checks both command
  definitions, the expansion permission and a positive city Q8 discount.
  `CanFormMilitaryFormation` at `0x2bf4770` checks domain 0 or 2 and the
  corresponding civic then technology for rank 1 or 2. Field units also
  require the supplied combat, air slot, rank, movement and levy state.

`CheckLiveEligibility` changes live research and reservations, revalidates
a queued unit and checks replacement, progress, stock and unchanged gameplay
RNG. Other synthetic tests cover order, preview, rejection and live placement
effects. The archived `original_CanTrain` result for Settler index 0 is true
in `c6-re/artifacts/linux-settler-production/native-1/action/setup-turn0/settler-turn-setup.json`.
`CheckRecordedProduction` checks that result at population two and three
positive `builder-legality` observations at population one for the Builder,
Scout and Warrior in the city batches listed below. These checks use a
simplified catalog. No engine process ran. Hero recall uses the parent city
and the [hero manager](heroes.md). Supply the religious enablement queries,
occupation, player flags, definition references,
unlock values, and any additional execution restrictions. The unbound
city has no existing roster or Great Works and uses a supplied sea mask.

## Unit training and completion

Bind `QueueEffects::units` to the owning city's `UnitTraining`. Size the
queue's `unit_modifiers`, the player's `entries` and the progress vector
for the unit catalog. Without a live grant player, supply research and
replacement queries or the standalone player table. For a changed front, bind `rules_for` to
resolve the new whole cost and type hash. Creation receives the unit type
and formation at the bound city location and returns a unit ID or no result.
Bind [city unit creation](training.md) to allocate the roster entry, formation
and placement, update statistics and recompute the next cost. An unbound
queue retains arithmetic on prevalidated orders.

* The first non-null upgrade reference goes through the player's build
  replacement lookup (`0x2bf4100`). `GetAvailableUpgrade` at `0x2bf4080`
  follows eligible upgrades recursively. Technology precedes civic at
  `0x2bf4190`. A cycle reachable from the candidate stops recursion at that
  candidate (`0x2bf4200`). The cycle walk advances one and two links at a time.
* The player's speed-adjusted resource cost (`0x2ba5b60`) doubles for
  formation 1 and triples for formation 2 (`0x2ba5b10`). At `0x28524c0`
  the city subtracts the whole part of the formation discount, then rounds
  the citywide reduction on that remainder and subtracts it. A strategic
  requirement costs at least one. These inputs assume resolved references.
* `OnNewFrontUnit` at `0x285abd0` reserves the cost when progress is
  nonpositive, even for a minor owner or waived requirement. Insufficient
  stock removes the order directly. A failed training check instead uses
  `JustPopFront`, which can release a major player's reservation through
  `0x285a1a0`. Both outcomes report `0x2842ce14`.
* `UpdateUnitProgress` at `0x284f8c0` sums the owner and city Q8 multipliers,
  multiplies by the combined government bonus and then scales the incoming
  multiplier. On the first ordinary update, a major player without a waiver
  releases the reservation, spends owned resources and reports the full
  cost to climate usage 3 before adding progress. Event `0x4d2a6519` uses
  kind `0x15d11e18` and carries unit index and formation.
* Failed training without an upgrade pops the order. A candidate uses its
  own multiplier and gets tested in formation 0. Rejection leaves stored
  progress alone. Otherwise XP2 pops the old front and inserts the candidate
  with the old formation via mode 2 (`0x285a955`). It overwrites destination
  progress with old plus incoming, then subtracts that entire sum from the
  original slot. This can leave a negative balance. The transfer and charge
  for positive transferred progress proceed even if insertion rejected the
  replacement. `CheckIfBuildFinished` re-reads the front after clearing
  overflow. Overflow still uses the original order's remaining cost.
* `CheckIfUnitFinished` at `0x2858a00` treats formation −1 as 0. It rechecks
  the sum of player and city extra copies after each creation attempt.
  A present formation class other than 2 grants positive completion yields
  per attempt using the speed-adjusted definition cost, as for buildings.
  Creation with a valid unit and city signals the game before the player.
  Then the city pays population cost once, capped at population minus one,
  unless waived. The independent unit population delta runs when the result
  is at least two. These effects precede popping the order, clearing progress,
  storing the hash and reporting `0x3182bc8e`. Creation failure suppresses
  the signals and leaves the remaining completion steps intact.

The Settler test also checks population 2 → 1 against the observation in
`c6-re/docs/linux-settler-production.md`. It observes the request for one
Settler and supplies an empty factory result. World allocation, placement,
the recorded unit ID, subsequent movement and signal subscriber state are
outside this check. The remaining training cases use synthetic inputs and
expectations from the pinned Linux disassembly. No live comparison ran.
There are no direct RNG draws here. External callees may use RNG.

## District and project bindings

The [city function records](functions/cities.tsv) give the direct tests,
status and limitations by Linux XP2 RVA. These paths use the pinned binary,
the local inventory of call edges and the district identity and save fields
in `c6-re/docs/linux-city-district-state.md`. The map and definition catalogs,
remaining legality queries and other players' managers are inputs. Bind the optional
contexts in `QueueEffects` and keep the referenced objects alive. With no
context, prevalidated orders still use resolved costs and multipliers.
Bound district and project orders read costs, hashes and local multipliers
from their context. The generic and district government percentages still
come from `ProductionRules`.

Initialize the district and project Q8 multiplier vectors to 256 per
definition. Initialize `zoning_plots` to −1. A node's `plot` is its resolved
order location. A district's zoning plot is independent of that field.
Supply `rules_for` if a rejection can expose an order without a bound cost.
`AddProgress` checks that new front after clearing carry. Overflow still uses
the previous front's remaining cost.

### Districts

* `OnNewFrontDistrict` at `0x285b190` restores a missing required location
  from zoning, then calls the separate results overload at `0x2857170`.
  This checks an incomplete one-per-city district against its zoning plot.
  For a completed repair, fallout sets a result flag without failing this
  call. Public CanZone at `0x28577e0` instead rejects fallout in execution
  mode. [District placement](district_placement.md) connects the city
  population, player roster, terrain checks and hexspace scan. Supply
  movement occupancy, war relations, location search and unlock modifiers.
  `HaveTechToZone` and `HaveCivicToZone` read the owning player's live
  research and culture components. Alternate unlock rows use those same
  ownership queries. The public call checks both prerequisites even when
  technology is missing. Failure of the queued legality check pops the order. On a
  valid plot, `PreCreateDistrict` at `0x285b640` writes zoning before the map
  builder runs. The builder must expose the new instance in the city's
  district order. The local model also accepts an already resolved record.
  A failed builder or missing record clears zoning but leaves the order.
  Bound sites run all
  three CanHaveDistrict queries, first with applicable permissions, then
  without feature removal and without resource harvest. The queue clears
  the affected feature and resource fields on the shared map. Unbound
  sites continue to accept supplied answers.
* Queue cost at `0x2855510` accepts the first district's positive locked
  cost. Otherwise it reads the player cache and can add half the normal
  Builder cost for a removed feature with no removal rows. Placement locks
  this cost before recomputing the player cache. The percent setter at
  `0x2854a60` uses even a zero cost when an instance exists.
* `RecomputeCost` at `0x2ae1310` uses model dispatch at `0x2f5d758`.
  Models 0 and 2 use district count, 1 uses the greater technology or
  civic percentage, 3 uses city count, and 4 and 5 use the difference
  from the average constructable count. Model 5 requires a positive
  whole average for a discount. The shared escalation table at
  `0x2f6d370` selects wrapped integer or exponential arithmetic. Models
  2–4 use the host double-precision exponential. Cross-library last-bit
  agreement is unverified. After whole speed adjustment the cached cost
  uses the Q8 ratio of 100 minus the era rate to 100, with a minimum of 1.
* `UpdateDistrictProgress` at `0x28504d0` calls the enemy occupancy query
  with the order location and true. Occupation pops the front at
  `0x2850575` and falls through to credit the original district. A missing
  type instead pops and returns. The incoming multiplier scales by the
  district multiplier and then by the combined government percentage.
  River, radius-one feature bonuses and an adjacent crossing from the city
  use the zoning plot. Each qualifying feature above 1.0 contributes,
  including duplicates. Progress reporting precedes the plot percentage
  event, which includes carry and requires a district and a value below 100.
* `CheckIfDistrictFinished` at `0x2859020` selects the first pillaged
  district of this type for repair. `RemoveDistrictProgress` at `0x285c5b0`
  acts only on the zoned plot. Another pillaged instance of the same type
  inherits zoning and progress at 100 minus the repair percentage. Otherwise
  both clear. Repair restores canal access, removes fallout and signals
  before the order is removed. See [district pillage](pillage.md) for
  transfer handling and the other effects of the shared setter.
* On creation, `PostCreateDistrict` at `0x2859b00` sets the live completion
  flag, invokes supplied completion effects and removes progress. Canal,
  culture bomb, capital move, appeal, player cost recomputation and starting
  buildings run through the corresponding bindings. A valid plot returns
  success even if the builder fails. The caller ignores the return. On the
  successful path event `0x3182bc8e` occurs both before and after the pop.
  Only the latter occurs on repair. Creation can grant a unit in formation
  zero. Nonzero religious strength requires a majority. River cleanup uses
  the original plot. Repeatable districts then clear zoning.

### Projects

Supply the same project rows in collection order to production and
`eras.people.projects`. XP2 project lookup at `0x1ffc3f0` tries an unsigned
index first, even for an empty slot. Larger keys use the first matching
entry in the type hash index. History hashes each name at `0x29ecad0`
and resolves its index at `0x29f2b70`. The local index builder derives
missing hashes from nonempty type strings and uses collection order for ties.
Admission, cost and completion use direct row access at `0x1fe4b10`.

* `CanAdvance` at `0x2853600` handles preview, admission and queued work.
  After the production ban, each effect-only row calls the player's
  `GetSpecialAllowedProject` with the original project index. Base,
  XP1 and XP2 call separately at `0x28536a9`, `0x28536ed` and `0x285373a`.
  Use `Simulation::PlayerEffects::Grants::Bind` to share the player's live counts.
  The first denial stops the check. The queue next checks other cities,
  player statistics, prerequisites, district replacements, consumed and required
  buildings, capital eligibility, damage cooldown, pillaging and fallout.
  Technology and civic prerequisites read the owning player's live graphs
  when their nodes are present; supplied queries cover contexts without them.
  Bind the player's building replacement table for both building checks.
  A −1 replacement skips the check. Preview returns after the repair
  cooldown and initial product checks, before pillaging and fallout.
  Mark hero projects and supply hero eligibility and the product queries.
  Product projects check mode permission and the corporation before preview returns.
  Execution checks product capacity, building slots and the corporation
  again with diagnostics, even on an existing order. The queued flag at
  `0x2854097` bypasses resource access, speed-adjusted
  unreserved stock checks and the base project's prerequisite building
  and pillage check. The XP2 required building is separate.
* `OnNewFrontProject` at `0x285b3a0` reserves each speed-adjusted resource
  cost, even on resumed or waived orders. A shortage pops the front and
  the loop continues. An accepted visual building uses PreCreateBuilding.
  `UpdateProjectProgress` at `0x28507e0` rechecks eligibility. With
  nonpositive progress and no waiver it releases the reservation, spends
  owned stock and reports climate usage 1. The start signal precedes
  adding progress. A major owner's removal hook at `0x285a1a0` can also
  release reservations after progress clears.
* Project cost at `0x2855620` uses model 1 for technology or civic progress
  and model 8 for a positive player cost-group count. Supply the optional
  string property `0x49a686f6` in `ProjectDefinition::cost_group`. At
  `0x26adb20` a missing property yields zero. A present string goes through
  `MakeHash`, even when empty. Completion uses the same key. A granted building's
  multiplier affects project progress. Conversions use the smaller of the
  entire cost and unscaled incoming amount, including old carry. They
  skip production. Each signed percent goes through Q8 division, then
  the bonus at `0xbcfe99b8` adds a second rounded product. Clamp each
  contribution at zero. Even a zero contribution sets the city's project
  hash. Bind the same `CityYields` that DoBuilds clears.
* `CheckIfProjectFinished` at `0x2859360` records raw progress. Defense
  repair estimates use the highest completed district damage divided by
  positive healing, then apply speed. Each check spends all progress
  regardless of cost. Healing multiplies in Q8 before taking whole points
  and calls TurnDistrict::ChangeDamage on every complete district. The
  project finishes only when none still has positive outer damage.
* A capital move precedes clearing progress, popping and recording the
  hash. `PostCreateProject` at `0x2859e60` increments statistics and the
  optional group count. The parent city supplies the owner independently
  of building production. Bind the city world and size each owner's
  `Stats::projects` to the catalog. Admission reads those same counters.
  Model 8 reads the group from player dynamic properties, where completion
  increments it. Standalone queues can supply `ProjectProduction::stats`
  for missing player statistics and its group map for a missing owner.
  Completion finishes the visual building, removes each
  present consumed building, requests the XP2 building grant, signals
  player then game, reports completion and removes the visual building.
  The game signal can record [space milestones](history.md#city-and-construction-events).
  Supply the ordinary visual building's completion context and bind
  `create_building` for the full grant with player replacements.
  Building removal at `0x28642c0` takes the owning queue to resolve the
  same managers used during completion. A missing index or a location of
  −1 skips every effect. The first signal sees the old building and plot.
  Removal then drops Great Work slots and any reactor, runs the coastal
  rule and clears the location through the wonder setter. It resets
  pillage and creation era before reporting `0xe074eef4` at the saved
  site, even during shutdown. Bind `BuildingWork::removing` and `report`
  for observers. Capture and disaster destruction also pass the city queue.

### Evidence and limitations

`CheckRecordedCampus` uses the selected and completed snapshots in the
Campus capture listed below. In `city-campus-{selected,completed}-player-0-0.bin`
the version 15 district starts at bytes 28528 and 28492 respectively.
Instance 131073 is at (19, 11) in city 65536 with type hash `0x71d9cd60`.
At relative bytes 40 and 44 the stored cost stays 63 and completion
changes from false to true. The signed zoning value after the same
hash at offsets 10835 and 10799 changes from 503 to −1. The three
`city-campus-*-random.bin` files are byte-identical. The test supplies
the initial player cost and district record, checks the local queue and
district fields, and leaves the recorded science change outside its scope.
The remaining district and project tests use synthetic inputs and
disassembly-derived expectations. There are no direct RNG calls in these
paths. Callback RNG and world effects were not compared. No engine ran.

## Checks against archived observations

For `CheckRecordedGranary` I checked the Linux capture documented by
`c6-re/docs/linux-granary-growth.md` in
`c6-re/artifacts/linux-granary-growth/native-1/action`. The Granary has
index 3 and hash `0xd26a83b4`. The values immediately after this hash in
`before-player-0-0.bin` and `granary-round-1/after-player-0-0.bin` give
these fixture-specific offsets and changes.

| Field | Before offset | Round 1 offset | Before → Round 1 |
| --- | ---: | ---: | ---: |
| Progress Q8 | 7877 | 7785 | 16639 → 0 |
| Construction plot | 8747 | 8655 | 502 → −1 |
| Location | 15377 | 15285 | −1 → 502 |
| Pillaged | 16032 | 15940 | 0 → 0 |
| Era created | 16584 | 16492 | −1 → 0 |

The round-one empty queue starts at byte 7201 and records 1023 Q8 overflow
and the Granary hash. The test supplies production 1024 Q8 for both amounts.
The count changes from zero to one in the companion
`inputs-1/turn-building-production-{before,after}.json` observations. Those
counts bracket both rounds. The isolated repair and percentage examples use
disassembly-derived expectations. No live engine comparison ran for them.


`tests/GameCore/City/BuildQueue.cpp` also includes six cases transcribed from the supplied
Linux captures under `c6-re/artifacts`. These are small numeric regressions.
The test needs no game files. For the first five cases the inputs are in
`action/city-batch.jsonl` under the roots below. The native fixture driver
`native/linux/city_production_batch.h` also supplies the Monument's first
selected and generic amounts, 257 and 129. The Settler case uses
`action/settler-turn-before.json` and `action/settler-turn-after.json`.
For this ordinary activation the test uses 1280 for both production inputs.
The snapshot reports one production yield.

| Case | Capture root | Completed queue byte offset | Overflow Q8 |
| --- | --- | ---: | ---: |
| Builder | `linux-city-builder/frozen-26d65f2/source/artifacts/native-city-builder-1` | 7313 | 257 |
| Scout | `linux-city-scout/frozen-5963fb92/source/artifacts/native-city-scout-2` | 7313 | 257 |
| Warrior | `linux-city-scout/frozen-5963fb92/source/artifacts/native-city-warrior-1` | 7313 | 257 |
| Campus | `linux-small-city-campus/frozen-fc3f6b70/source/artifacts/native-small-city-campus-1` | 7261 | 257 |
| Monument | `linux-city-production/frozen-0308dce/source/artifacts/native-city-production-1` | 7257 | 257 |
| Settler | `linux-settler-production/native-1` | 7257 | 1279 |

I checked the completed player-zero component in each capture against the
queue writer at `0x284c220`. Each listed offset begins with version 16 and
an empty queue. For these specific snapshots the raw overflow, salvage
and previous hash are at relative byte offsets 6821, 6825 and 8041.
The corresponding hash-indexed progress entry is zero. The Monument's
intermediate states show an idle carry of 1024 followed by progress 1281
and zero carry. These offsets are observations specific to the recorded
catalogs and empty completed queues. They are unsuitable for general save
decoding.

## Boundaries

The component still requires some external legality checks, player unit
costs, loaded building rules, occupancy queries, world
creation, notifications and other subscribers. Queue vectors must be sized for the definition catalog.
Out-of-range indexed updates throw before changing state. A positive cost
that wraps to a zero Q8 denominator throws instead of attempting native
integer division by zero. These are standalone safety checks.

This is a component-level reconstruction without a command or snapshot
binding to Game. The arithmetic and local queue updates use no randomness.
The tests make no claim about RNG consumed by omitted callbacks, full city
state or live execution of the original engine.

## Queue changes and decisions

`JustPopFront` at `0x284db80` runs the removal hook before erasing an order.
Only an active unit, building or project with no positive progress can
release a reservation. A remaining order sets a pending flag. `PopFront`
checks it immediately, while completion in `AddProgress` waits until
overflow has been updated. A new front handler can remove its order and
cause a nested check. A successful nested check also reports at the outer
level. Shutdown preserves the pending flag.

The city supplies front handlers and reservation removal through
`QueueEffects`. Bound contexts handle the four category-specific front branches. Event `0x92492f56` carries change `0xd3a03c77` for a
new front or `0x6f471c0c` for clearing a nonempty queue. `CheckProduction`
at `0x284f6e0` requests a production decision for a live city with no
front. `CheckProductionDecision` binds the request to the
[notification](blocking.md) and checks expiry when a new order arrives.
The host owns delivery and duplicate filtering.

## Building start and placement

The progress path at `0x284ff30` checks saved progress before scaling
the incoming production. On nonpositive stored progress it visits matching
start costs in definition order unless strategic resources are waived.
Each cost first reduces the reservation, then owned stock and finally
calls the climate consumption handler. The stockpile can clamp the amount
while the handler still receives the definition cost. This path has no
major-player check. The reported percentage includes the carried overflow
that is cleared when the update returns.

Bind `BuildingCompletion::work` for those costs, building type, city center
and event handlers. Ordinary placement at `0x2852980` uses the center
without a prerequisite. With a district manager, `HasPrereqDistrict`
at `0x2886100` requires a completed district of the requested type or
a replacement. Implicit placement and [purchases](purchase.md) use the
first completed match. An explicit plot only needs a matching district
there, even if unfinished, once the city has passed the completion test.
Without a manager, supply the ordered eligible plots in `district_plots`.
An existing religious building under construction at that plot takes
precedence over a conflicting exclusive building. When the supplied
religious list is empty, the queue scans the bound catalog. Removal uses
the incumbent’s work context. Removal at
`0x285bbe0` restarts at the beginning after
each matching queue deletion. It clears the saved progress and checks for
an idle city even when no order was removed.

The tests exercise synthetic definitions, ordered resource callbacks,
construction and repair reports and repeated orders. Map lookup,
visibility and world effects still need initialized state or callbacks.
See [wonder construction](wonders.md) for feature removal, harvesting and district creation.
