# National parks and rock bands

The [function records](functions/culture_operations.tsv) cover 56 Linux XP2 addresses. The [direct checks](../tests/culture_operations.cpp) use synthetic initial states. The supplied Linux research had no matching operation fixture. Evidence comes from the pinned build 15296837 disassembly and the local function inventory. No engine comparison was run.

## Binding

Call `culture_operations::RegisterAvailable(registry, tourism)` after loading operation definitions and before `registry.Bind(context)`. Each registration uses the definition's collection index. The lower-level `DesignatePark::Register` can bind parks alone.

* Use the same [builder](builder.md), [city store](found_city.md), [unit lifetime manager](unit_lifetime.md) and movement records as the queue. Plot owner, owning city ID, district, improvement, appeal and feature come from the plot yield layer. Supply the builder's mountain flags. Populate both the park list and the matching builder flags when loading existing parks.
* Supply XP2 unit and building extensions by type hash, concert results in collection order, wonder value, level and promotion limits, park parameters and player modifiers. The caller owns the band records in `Tourism::bands` by player and full unit ID. Initialize and retire them with the corresponding units. Call [RockBand::Initialize](promotions.md) with the unit's live experience for extra promotions. Use `has_name` for a resolved veteran name, otherwise the handler treats an assigned citizen name as nonempty.
* Supply the placement query used by `StartingGrants::IsValidLocation`, the performing player's [tourism roster](civics.md) with live culture components, major-war status for peace bonuses, and the city's identity context for loyalty. Bind construction and performance subscribers through `constructed` and `performed`. Keep these views stable through each call.

## Designate Park

At `0x2d9c550` the visible-only check stops after location and charge checks. Full admission searches the eligible tiles for the unit's actual position. Candidate diamonds share a city ID and must have a passable tile. A mountain or natural wonder bypasses the minimum appeal of two. Candidates are sorted by total appeal before excluding adjacent bases and vertical overlaps. The code shares the descending sort used by tourism locations, including its tie behavior.

Execution at `0x2d9c6c0` repeats full admission, resolves the base, reports the start, records the park and dispatches the construction signal before spending a charge. A depleted formation-class 2 unit enters delayed destruction. Survivors finish movement. Both start flags remain untouched.

Run `ComputeParkAmenitiesForPlayer` at the amenities update, and bind `RecordTourismFromParks` to the player's `TourismWorld::record_parks` callback. City tourism can query `GetParkTourismForCity`. The base tile's current owner receives the credit. Positive appeal totals use the founder's Q8 modifier truncated to an integer multiplier. Park removal and transfer cleanup remain external.

## Tourism Bomb

At `0x2dc9fe0` a valid request location must match the unit. Movement and placement restrictions also apply to visible-only queries. Naming, foreign major territory, prior performances and venue eligibility are soft failures. A direct handler can bind a numeric preview. Admission excludes pillaged buildings and districts, but `0x2bf2910` still adds their value when some other venue qualifies. The improvement bonus requires an intact improvement.

At `0x2dca2a0` execution checks the unit type again and uses the current plot. It draws through the existing weighted-vector gameplay RNG. The weights count outcomes of three six-sided dice between level-adjusted thresholds. Preview computes the surviving fraction in Q8 before subtracting its percentage from 100. The performance applies existing album sales and the result percentage, then applies the peace modifier with a second signed integer division.

The primary tourism change and tourist recomputation precede concert history, album sales, promotion and level changes. Loyalty precedes tourism for nearby third parties, religion conversion and the culture, faith, gold and science grants. Each nearby major gains at most one tourism entry regardless of the number of cities within range. The performance signal precedes delayed death or movement exhaustion. A missing result row still consumes the draw and sets both start flags.

Tests check exact RNG counters and seeds for successful and fatal concerts, rejection without draws, the extra draws from a promotion pool, and an operation executed through the queue. Visual state, localized names, preview strings and observer reports are omitted. Placement, promotion generation, death cleanup and religion effects inherit the limitations of their respective modules.
