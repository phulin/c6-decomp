# City production

`CityBuildQueue` models the accounting for a city's ordinary, already legal
production orders. It owns an ordered list of items, separate signed Q8
progress vectors indexed by definition within each category, district
building bonuses, shared overflow, deferred salvage and the previous type
hash. Two orders for the same unit share progress even if their formations
differ. A completed front consumes one order at most.

The caller supplies the definition hash, whole cost, yield and resolved
modifiers for the item being evaluated. For an update, use the current
formation's cost. For a front turn estimate or unit percent, XP2 asks for
the default formation's cost. The `yield_q8` argument is the city's yield
for the production kind. Projects use the ordinary production yield in
turn estimates. `base_q8` is the generic city yield used for overflow.
All quantities ending in `_q8` count 1/256 units. A multiplier of 256
means 1.0. Supply 256 for an inapplicable river multiplier.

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
| Check completion | `0x2858a00`, `0x2858e80`, `0x2859020`, `0x2859360` | Ordinary successful completion clears that type's progress, removes the front and records its hash in category-specific order. For districts we model the path with a matching plot and no other repair target at `0x2859bd5` and `0x285c6d5`. |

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

## Required production

[GetCurrentBuildProgressRequired](functions/queue_query.tsv) returns the
front order's whole cost. Empty queues and kinds outside 0–3 return zero
without consulting any cost query. The jump table at `0x2f200d0` selects
one of four calls. Units pass their queued formation. Buildings and
districts pass feature −1. Neither cost callee reads the resource argument
in this build (`0x2854870`, `0x2855510`). Projects pass only their index.
The query forwards the signed result without subtracting progress or carry.

Bind `ProductionCostQueries` to the city and owner. The native owner lookup
before reading the front ends in a pointer read at `0x1fcc1b0` whose result
is unused. The four cost calculations remain external. `CheckRequiredProgress`
checks dispatch and arguments directly. Its injected Monument and Campus
costs match the `required(queue)` observations in the archived city batches
below, including Monument progress of 1281 Q8 at cost 60. These are unit
tests of the query, with no live engine comparison or cost derivation.

## Ordinary building completion

Pass a borrowed `BuildingCompletion` to the queue update to connect it to
the city's `CityBuildings` and optionally game-wide `BuildingStats`. Omitting
the argument retains the isolated queue accounting path. Size the building
records, construction plots and progress by building definition and initialize
unused construction plots to −1. Placement legality is an input. A nonnegative
plot index represents a valid, resolved map location. The native coordinate
conversion and map lookup at `0x2864270` are outside this component.

The [per-function table](functions/building_completion.tsv) lists the direct
tests and RVAs. The Linux XP2 call sites in `edges.tsv` and disassembly show
the following sequence.

1. `CheckIfBuildingFinished` at `0x2858e80` resets the finished flag. A building
   front sets the whole cost, then a known definition supplies raw progress.
   The status preserves progress before clearing, including excess Q8. Meeting
   cost pops the front and sets the previous hash. The model uses the progress
   vector extent for the definition lookup.
2. Pillaged buildings take the repair branch. On an ordinary existing plot
   the local effects of `SetPillaged` at `0x2864ba0` clear the flag and set
   progress to 100 percent at `0x2864dbd`. Repair clears the construction plot
   and updates the era without granting creation bonuses or changing the count.
   Bridge effects, notifications, signals and appeal changes are omitted.
3. Otherwise plot −1 skips creation. `PostCreateBuilding` at `0x2859570`
   falls back to the stored plot for an invalid direct argument. For ordinary
   buildings the loop at `0x2859744` grants positive completion percentages
   in yield definition order. A caller-supplied player yield sink receives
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

The creation path assumes ordinary noncapital buildings without Great Work
slots, placement effects or defenses. Wonders are rejected with an attached
completion context. City rules callbacks, appeal, reports and other signal
listeners remain outside this reconstruction. The local path draws no RNG.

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


`tests/production.cpp` also includes six cases transcribed from the supplied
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

The component accepts prevalidated, ordinary orders and resolved inputs.
It omits order legality, insertion, cost and yield derivation,
upgrades, special projects, occupied plots, resource handling, entity
creation beyond the ordinary buildings above, population changes, new-front
processing, notifications and
other callbacks. Queue vectors must be sized for the definition catalog.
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

The city supplies the four front handlers and reservation removal through
`QueueEffects`. Event `0x92492f56` carries change `0xd3a03c77` for a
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

Bind `BuildingCompletion::work` for those costs, building type, city center,
district plots and event handlers. Ordinary placement at `0x2852980`
uses the center without a prerequisite, otherwise the requested valid
district plot or the first matching one. An existing religious building
under construction at that plot takes precedence over a conflicting
exclusive building. Removal at `0x285bbe0` restarts at the beginning after
each matching queue deletion. It clears the saved progress and checks for
an idle city even when no order was removed.

The tests exercise synthetic definitions, ordered resource callbacks,
construction and repair reports and repeated orders. Map lookup,
visibility, district filtering and world effects remain supplied.
The wonder placement branch still needs terrain and harvesting behavior.
