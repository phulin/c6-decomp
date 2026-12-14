# Builder improvements

[Function records](functions/builder.tsv) cover the Linux XP2 Build Improvement
operation, plot eligibility and placement, resource changes, a construction boost
handler and unit charges. This operation builds on the unit's own plot. The
[adjacent operation](builder_operations.md) shares its placement, visibility,
description and culture bomb logic.

## Integration

Register a `GameCore::Unit::Operations::XP2::BuildImprovement` in `Simulation::SkipTurn::Context::handlers` at the
initialized runtime ID. `MakeRequest` finds the handler by hash and allocates
fresh parameters. The `parameters->improvement` field holds the improvement
reference separately from [request modifiers](unit_operations.md). Queued copies share
the same object. The manager supplies no result map. Call the preview overload
directly with a fresh `Preview` to query choices, projected effects and reasons
for failure. A missing or unresolved reference can list choices but cannot execute.
The preview represents description and rejection values before localization.
Bind `used_great_person_charges` to `GreatGrants::HasUsedActionCharges` for
Great People. A fresh individual produces a retirement warning. The warning
itself has no effect on the unit's remaining charges.

Bind `GameCore::Map::Improvement::Builder` to a [founding world](found_city.md) and the
[plot yield rules](plot_yield.md) for the same initialized map. Bind the
[cleanup world](cleanup_orders.md) with `Simulation::CleanupOrders::World::BindBuilder()`
so fallout checks use the live player permission rules; an unbound cleanup
world denies work on fallout. Supply aligned definition indices including the
improvement build rows, valid terrains, resources and units. The operation
reads acquired technologies, civics, movement, formations, occupants and
charges from the starting roster. The yield players should borrow that same
research state. Supply initialized visibility, districts, city IDs, area counts,
city worker inputs and any special permissions. The yield plot is authoritative
for placement checks.
Placement writes the signed 16-bit type to that plot and updates the founding
plot's improvement view. The latter also stores the improvement owner.
The host must keep the two plot views consistent across other map operations.

The resource subscriber uses the political owner's `GameCore::Player::Resources` and
`ResourceEffects`. Bind its allocation callback to `AllocateLuxuries` using the
current owned cities. Use the same consumption definitions for the builder and
the stockpile. `StockpilePlot` builds the input for the next activation from the
current plot. The caller supplies purchased plots in city order and any city
bonuses. The boost subscriber reads the revealed resource layer independently
of visibility by prerequisite. Supply the boost rows and trigger dispatcher.
The Iron test dispatches to the existing technology award function. General
boost requirements and other subscribers remain external.

## Placement definitions and observer changes

`LoadPlacementRows` in [Instance.hpp](../include/GameCore/Rules/Improvements/Instance.hpp)
accepts prehashed terrain and feature placement rows. Supply the technology
hashes in collection order and the civic hashes on their definitions. The
loader performs the two sets of first-match scans from `0x2a398f0` and
`0x2a3abc0` once, replacing the builder's resolved terrain and feature lists.
It preserves row order within each improvement. Use valid prerequisite names
or absent values. Malformed joins with conflicting name and reference fields
are outside this representation. Reload after changing definitions. Player
acquisitions are checked at placement time.

The neighborhood predicates at `0x2a3d530` and `0x2a3d620` both use a
center-inclusive radius of one. The second filters completed specialty
districts by plot owner. Player-specific resource tests read the live reveal
layer when bound. Class flags have priority in the order sea resource,
bonus or luxury, then luxury alone. Explicit rows take precedence over all
three flags.

`RestoreVisibility` reports the current revealed state only for a matching
remembered improvement. `SwapVisibility` takes the previous observer after
the local observer changes. An absent previous observer triggers a full
restore. Otherwise it compares both players' cached types and sight states
in dense plot order. It reports differences even when updates are muted,
skipping plots with no remembered improvement for either observer. Neither
operation changes the caches. The reporting subscriber handles delivery.
The [direct tests](../tests/GameCore/Map/Improvement/Builder.cpp) use synthetic definitions and sight
layers. Static evidence comes from the pinned Linux XP2 disassembly.

## Economic rules

Bind `World::economy` to a [monopoly manager](monopolies.md) sharing the same
world and purchased plots. Supply the resolved Currency and Economics indices
and the two required resource counts. The manager owns control totals, business
records, map supply and player allowances. Construction invokes
`CalculateResourceMonopolies` after revealed improvement updates. Supply the
game's other signal subscribers to refresh counts and business records. Without
this binding the caller can still supply the player allowance, site query and
monopoly calculation.

- `0x2649140` requires Currency, a luxury resource, enough controlled copies and
  no matching domestic Industry or Corporation. `0x264a730` additionally checks
  ownership, the resource row and the absence of either business anywhere on
  the owning city's purchased plots.
- `0x26494f0` checks each existing Corporation. Ties favor the incumbent.
  The challenger needs an Industry on the resource, Economics and enough
  controlled copies, capped by world supply. `0x264aa30` also requires an
  unpillaged Industry on the target and a compatible Corporation definition.
  On failure the outer handler rechecks the requested mode and can report
  a missing Industry even when an Industry occupies the target.

## Culture bombs

Builders read the same [ordered triggers](civics.md#prerequisites-and-culture-bomb-triggers)
as buildings and districts. Call `CultureBomb::BindImprovements` for both
builder operations and `BindConstruction` on the city's building and district
production objects. Keep the bomb manager, city and production objects alive
while the callbacks are installed. The closures read the current city owner
and the player's current trigger list at completion.

At `0x2be46c0` the owning city of the source plot supplies the player
and the origin for the maximum purchase distance. The six directions
are processed immediately. The previous owner and center are saved
before acquisition. The predicate at `0x2be5400` compares only the
previous owner. Only successful acquisitions add records. After the scan
the host receives one notification request per previous owner in order of
first success, including the unowned sentinel. The local record initializes
this field to −1 until assigned. XP2 only initializes the coordinate.

At `0x2be4ab0` unowned tiles skip diplomacy and conversion. For owned
tiles, the previous city's queue can lose an unfinished wonder or district.
The district path calls both city and queue removal by type. Bind the prior
city's placement manager and building work or supply removal callbacks.
Completed wonders and districts are protected. A buildable improvement is
restored after [annexation](found_city.md), including its prior pillage state.
Bind the pillage manager for damaged improvements and the improvement entry
manager for synchronized plot state during annexation signals.

An acquiring player with the conversion flag and a founded religion uses
the religion held by a majority of their cities. The decision precedes
annexation. The pressure change follows it, using twice the pressure needed
for a majority. The city religion interface takes responsible player −1 and
does not expose the native change reason 9. Supply `CultureBomb::relations`
to count each owned capture and emit the [requirement signal](relation_requirements.md).
The optional count callback serves callers without this binding.

The pinned Linux disassembly and debug types supply the record fields and
branch order. The synthetic construction test covers unowned acquisition
from a building and the loss of a district and wonder to a district trigger.
It checks the two cities, queue cleanup, the requirement transition, grouped
notices and the gameplay draw count. No live engine comparison was run.

## Native decisions

- At `0x2dc2230`, movement, positive charges, fallout permission and exclusion
  of adjacent-only definitions precede the visibility-only success. The active
  drought test compares the raw request value. Hash lookup at `0x2dc3150`
  treats unsigned values below 2048 as indices. The explicit request checks
  tech, civic, spent Great Person actions, economic rules, unit type and plot.
  Positive yields and extraction use the raw request value. Appeal uses
  Q8 arithmetic and housing uses single precision when divided by a positive
  tile count. A nonzero fortification grant adds a description with the defense
  modifier as its numeric argument. Actual fortification uses the grant value.
- The candidate list uses prerequisites, valid units and build permissions.
  It can include improvements illegal on this plot. Independently,
  `0x2dc31b0` requires a vacant plot with a city, accepts the city's AI choice
  and otherwise takes the first buildable definition passing placement.
- A matching visible resource at `0x2a398f0` can permit the improvement even
  without a terrain row. Enforced terrain uses membership here. The independent
  terrain path checks civic and technology requirements. The explicit adjacent
  resource branch compares the row index to raw resource types. The class
  branches use revealed resource types. The radius-one neighbor iterator
  includes the center. The six-direction scans exclude it.
- Replacement clears the previous owner and type before the destruction
  signal. It then installs the new type, resets pillage, writes direction,
  updates area count and owner, and signals construction. Sight changes visit
  the center then six directions. Selected resource and boost subscribers run
  synchronously before the supplied construction hook. The relative order of
  all native subscribers is unverified.
- The inventory classifies `0x2a39380` as presentation, but the function also
  updates the revealed improvement cache for living players who have revealed
  the tile and for observer 1000. Disabling visibility messages suppresses
  plot reports while preserving those writes and the owner reports. Removal
  alone leaves the cached type to other subscribers.
- Observer reports use the actor's coordinates before request resolution. Unit
  visibility uses the local player's sight, falling back to the observer only
  if the local player is absent. Supply the visibility manager's team visibility
  query for unit reports. After worker reallocation the city report carries
  that city's owner and component ID.
- At `0x2dc32f0`, placement and any culture bomb precede the start report,
  fortification grants and worker reassignment. The first matching unit row
  controls charge consumption, with a default of one charge. Change wraps the
  signed sum before flooring at zero and reports new and old amounts for any
  nonzero delta. An exhausted unembarked combat unit finishes moves. Other
  exhausted units enter delayed destruction. This uses the existing partial
  removal and formation logic. Final disposal remains separate.

## Evidence and bounds

The starting evidence was `c6-re/docs/linux-plantation-luxury.md` and
`c6-re/evidence/linux/{plantation,iron-mine}-source/`, including the rule rows
and annotated eligibility and boost paths. The matching local Linux XP2
binary has SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
Disassembly supplied the control flow, widths, comparisons and call order.
[Tests](../tests/GameCore/Map/Improvement/Builder.cpp) use initialized C++ fixtures and compare selected
fields manually transcribed from archived observations under `c6-re/artifacts/`.

| Capture and checkpoints | Checked values |
|---|---|
| `linux-plantation-luxury/native-1/action/plantation-*.json` at (17, 8) | Owned Tobacco 0 → 1 → 1. Both cities receive 1 → 2 → 2 luxury points. Amenities change from 3 and 1 to 4 and 2. |
| `linux-iron-mine-stockpile/native-2/action/iron-mine-*.json` at (19, 7) | Iron stays at zero on construction. The Wheel reaches 7936 Q8 and Iron Working 14336 Q8. Next activation gives two Iron and 512 Q8 per turn. |

The tests run resource activation for the following checkpoint. They do not
simulate the preceding production or movement or the full intervening turn.
The rejection, worker scoring, adjacency, special permissions, final charges,
signal order and unchanged random state checks are synthetic. No live engine
comparison was run. The selected paths contain no direct random draw. External
decisions, scripts, sight effects, annexation, climate and signal subscribers
may change additional state or use RNG. The new business, cache, culture bomb
and report tests use synthetic states and pinned disassembly. Localized text
and report delivery remain external. Definition references
are resolved on input. Malformed rows, stale city IDs and serialization are
outside these checks.
