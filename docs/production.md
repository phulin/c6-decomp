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

## Checks against archived observations

`tests/production.cpp` includes six cases transcribed from the supplied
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
It omits order legality, insertion, cost and yield derivation, repairs,
upgrades, special projects, occupied plots, resource handling, entity
creation, population changes, new-front processing, notifications and
other callbacks. Queue vectors must be sized for the definition catalog.
Out-of-range indexed updates throw before changing state. A positive cost
that wraps to a zero Q8 denominator throws instead of attempting native
integer division by zero. These are standalone safety checks.

This is a component-level reconstruction without a command or snapshot
binding to Game. The arithmetic and local queue updates use no randomness.
The tests make no claim about RNG consumed by omitted callbacks, full city
state or live execution of the original engine.
