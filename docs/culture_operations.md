# National parks and rock bands

The [operation records](functions/culture_operations.tsv) cover 102 Linux XP2 addresses and the [Rock Band effects](functions/rock_band_effects.tsv) cover another 42. The [operation checks](../tests/c6/culture_operations/culture_operations.cpp) and [effect checks](../tests/c6/rock_band_effects/rock_band_effects.cpp) use synthetic initial states. The supplied Linux research had no matching operation fixture. Evidence comes from the pinned build 15296837 disassembly, the local function inventory and the Rock Band field list in `c6-re/evidence/linux/unit-wire-contracts.json`. No engine comparison was run.

## Binding

Call `culture_operations::RegisterAvailable(registry, tourism)` after loading operation definitions and before `registry.Bind(context)`. Each registration uses the definition's collection index. The lower-level `DesignatePark::Register` can bind parks alone.

* Use the same [builder](builder.md), [city store](found_city.md), [unit lifetime manager](unit_lifetime.md) and movement records as the queue. Plot owner, owning city ID, district, improvement, appeal and feature come from the plot yield layer. Supply the builder's mountain flags. Populate both the park list and the matching builder flags when loading existing parks.
* Supply XP2 unit and building extensions by type hash, concert results in collection order, wonder value, level and promotion limits and park parameters. The caller owns the band records in `Tourism::bands` by player and full unit ID. Initialize and retire them with the corresponding units. Call [RockBand::Initialize](promotions.md) with the unit's live experience for extra promotions. Use `has_name` for a resolved veteran name, otherwise the handler treats an assigned citizen name as nonempty.
* Supply the placement query used by `StartingGrants::IsValidLocation`, the performing player's [tourism roster](civics.md) with live culture components, major-war status for peace bonuses, and the city's identity context for loyalty. Bind construction and performance subscribers through `constructed` and `performed`. Keep these views stable through each call.
* For park and concert visibility, bind the initialized [visibility manager](visibility.md) to `Initializer::visibility` and supply its team visibility query. An unbound manager suppresses visibility-dependent reports. Local player visibility at `0x290b9f0` falls back to the local observer when the player is −1.

## Park component and unit requirement

[Park function records](functions/parks.tsv) cover 20 additional Linux XP2
addresses. The supplied research lists the removal call in
`tools/linux/small_fixture_city_raze.py`. The behavior here comes from
disassembly of the pinned Linux XP2 library. The [park tests](../tests/c6/culture_operations/parks.cpp)
and the registered manager case in [city transfer](../tests/c6/city_transfer/city_transfer.cpp)
use synthetic state. No engine comparison was run.

For the `GameNationalParks` entry in the [game registry](game_components.md),
return a factory calling `NationalParks::CreateComponent(builder)`. The
builder must outlive the manager. The registered game supplies the index for
`Get` and `Edit`. XP2 initialization at `0x2a04e30` binds the game and clears
the park list. Reset and shutdown clear the list without dispatching park
removal events. All three clear the corresponding builder flags in this
simulator. The player tourism modifiers and city amenity balances remain
intact. The native turn method at `0x2a04e90` returns immediately. Save
archive synchronization and allocator metadata are outside the simulation.

Register `REQUIREMENT_UNIT_PLOT_HAS_NATIONAL_PARK` through
`PlotConditions::Register`. Bind the harvest world's parks or install the
game component before initializing the requirement. Keep the manager stable
while subscribed. Supply `PlotConditions::unit`, the context plot interface
and resolved arguments. Forward movement through `PlotConditions::unit_moved`.
Construction and removal dispatch automatically. Any park change invalidates
the requirement. At `0x23f4a70` each matching context or subject unit ID
causes a separate invalidation, even when both refer to one unit.

At `0x23f48c0` the center comes from the context unit. The visitor at
`0x241ae60` tests each park tile against inclusive signed distance bounds.
`MinDistance` and `MaxDistance` use the plot arguments' Q8 range fields and
default to one. A range including zero admits the unit's own tile.
`SameOwner` defaults to false. Enabling it compares the current owner of the
visited tile with the unit owner. The simulator rejects negative maxima
before the unsigned radius conversion. In particular, a native radius of
`UINT32_MAX` would keep iterating after rollover.

## Designate Park

At `0x2d9c550` the visible-only check stops after location and charge checks. Full admission searches the eligible tiles for the unit's actual position. Candidate diamonds share a city ID and must have a passable tile. A mountain or natural wonder bypasses the minimum appeal of two. Candidates are sorted by total appeal before excluding adjacent bases and vertical overlaps. The code shares the descending sort used by tourism locations, including its tie behavior.

Execution at `0x2d9c6c0` repeats full admission, resolves the base, reports the start, records the park and dispatches the construction signal before spending a charge. A depleted formation-class 2 unit enters delayed destruction. Survivors finish movement. Both start flags remain untouched.

At `0x2a04ea0` the last natural wonder in base, northwest, northeast and north order supplies the feature name. In its absence the base tile's owning city supplies the name. Bind `park_name` to resolve and format it at creation. The stored name defaults to empty. A park ID has the founding player, component type `0x48` and base plot index. After construction subscribers run, the manager reports the base and then the local observer's revealed state for each corner. Disabling visibility messages suppresses those reports.

Call `RemovePark` for a tile or `RemoveParks` while the base still belongs to the city being removed. The first report uses the selected tile or city base. After rebuilding the park list and clearing the builder flags, the manager reports each removed park's base and current owner and dispatches `removed`. At `0x2a594d5` ordinary city destruction calls the registered manager before placement cleanup. A transfer skips that call. Terrain that becomes impassable also removes its park. The explicit harvest manager takes precedence over the registry. Report subscribers must keep the park list stable during traversal.

Bind `ComputeParkAmenitiesForPlayer` to `ResourceEffects::compute_park_amenities`. The two ranking callbacks compare descending signed appeal and ascending map distance from the base to the candidate city. Both use the same partition order as the tourism sort. The initial order for cities is recycled slot order.

Bind `TourismWorld::parks` to record park tourism after city tourism. This takes precedence over the `record_parks` callback. City tourism queries `GetParkTourismForCity` through `tourism::Rules::parks` or the registered manager. The base tile's current owner receives the credit. Positive appeal totals use the founder's Q8 modifier truncated to an integer multiplier.

## Concert modifiers and venue search

The caller binds each effect to a live subject. Pass the performing player's `GrantPlayer` for album sales and `tourism.EditRockBand(unit)` for unit effects. `RockBand::GetAlbumSales` at `0x2c45230` adds the current player modifier unless the owner is −1. Removing that effect preserves the band's own sales. Read and write access share the same band record. The simulator does not track native save archive dirtiness.

Supply resolved `rock_band_effects::Arguments` before applying a modifier. The caller resolves `DistrictType`, `ImprovementType` and `YieldType` to collection indices. Missing references default to −1 and initialization succeeds. Apply indexed effects only with valid indices, as the native array access assumes them. The simulator stores these arrays as sparse maps with a default value of zero. Numeric arguments use signed Q8. `AsInt` at `0x1fccdb0` shifts right by eight bits, so a raw −1 becomes −1.

Level and tourism additions use independent counters for each venue. The range effect reads `Modifier` then `Range`, and changes the range before the percentage on both apply and removal. An absent or false `Convert` subtracts one from the conversion count. A positive total enables conversion. All these updates use signed 32-bit wrapping arithmetic. The host supplies effect dispatch and the timing of promotion modifiers.

`Tourism::GetActivationPlots` at `0x2c45310` clears the output and uses the performing player's revealed plots. Radius −1 visits the whole map in increasing index order. A nonnegative radius requires a placed unit and visits its location followed by the regular neighbor rings. The visitor at `0x2c45410` skips null or unrevealed plots before testing full venue eligibility. The search consumes no gameplay draws.

The `modified_performance` check applies and removes improvement bonuses before performing. With the level effect active, the top bucket grows from 35 to 56 outcomes. Seed one then selects that result. The live sales and peace modifiers turn 111 base tourism into 180, with 90 tourism for a nearby major and 135 gold for the performer.

## Tourism Bomb

At `0x2dc9fe0` a valid request location must match the unit. Movement and placement restrictions also apply to visible-only queries. Naming, foreign major territory, prior performances and venue eligibility are soft failures. A direct handler can bind a numeric preview. Admission excludes pillaged buildings and districts, but `0x2bf2910` still adds their value when some other venue qualifies. The improvement bonus requires an intact improvement.

At `0x2dca2a0` execution checks the unit type again and uses the current plot. The common exit at `0x2dca700` sets the removal flag even for an absent or ineligible unit and for an unowned target. Those early exits leave the action flag unchanged and consume no RNG. Once the target and unit definition resolve, the handler draws through the existing weighted-vector gameplay RNG. The weights count outcomes of three six-sided dice between level-adjusted thresholds. Preview computes the surviving fraction in Q8 before subtracting its percentage from 100. The performance applies existing album sales and the result percentage, then applies the peace modifier with a second signed integer division.

The primary tourism change and tourist recomputation precede concert history, album sales, promotion and level changes. Loyalty precedes tourism for nearby third parties, religion conversion and the culture, faith, gold and science grants. Each nearby major gains at most one tourism entry regardless of the number of cities within range. The performance signal precedes delayed death or movement exhaustion. A missing result row still consumes the draw and sets both start flags.

The owner observer or observer 1000 receives coordinates before the start event. The handler samples unit visibility once for both the concert opening and the result. At `0x2bf2b90` the loyalty report uses current plot visibility independently of unit detection. Each positive yield bonus gets a separate report after its balance changes if the observer can see the performing player. Production and food modifiers are read without granting either yield. The visible result carries the result index followed by the amount. A visible performer owned by someone other than the local player also generates an amount report. These reports precede the performance signal.

Tests check exact RNG counters and seeds for successful and fatal concerts, rejection without draws, the extra draws from a promotion pool, and an operation executed through the queue. The simulator retains numeric event payloads. Rendering, string localization and preview text remain external. Placement, promotion generation, death cleanup and religion effects inherit the limitations of their respective modules.
