# City growth in Gathering Storm

`GameCore::City::Growth::DoCityGrowth(city, inputs, economic)` applies one growth step to the
city's population and stored food. Supply current values after production has
resolved and before the population changes. For example, on Standard speed a
city of population two consumes four food. Five food produced with one spare
housing and Content happiness adds half a food.

```cpp
Simulation::City city{2, 0};
Simulation::GrowthInputs inputs{5 * 256, 3, 1};
GameCore::City::Growth::DoCityGrowth(city, inputs, Simulation::Economic{100});
// Population stays at two. Stored food is now 128 in Q8.
```

`GrowthInputs` holds resolved food yield, housing, net amenities, loyalty, the
accumulated city growth adjustment and the starting era growth rate. Defaults
assume full loyalty, zero city adjustment and an Ancient start. Loyalty and food
use signed Q8 units, with 256 units per point. The city adjustment is a Q8
fraction. The starting era rate is a whole percentage. Housing and amenities are
whole points. Existing `AddGrowth` and CLI commands take an already adjusted Q8
delta and remain independent of these inputs.

Bind `GrowthInputs::start_era_rates` or `CityTurnInputs::start_era_rates` to
read the configured starting era at each modifier query. `GrowthRates` borrows
the initialization configuration and a signed rate column aligned with its
`start_eras`. The lookup at `0x2b2be90` resolves the configured era as an
Era index or hash, then uses that **index** to find a StartEra. The second
lookup at `0x28e5c10` accepts an in-range index before looking for a matching
type hash. No matching StartEra gives one percent. A present zero rate stays
zero. Supplying a row without its rate is an input error. Without this binding
the resolved `start_era_growth_percent` applies.

`GameCore::City::Growth::ChangeOtherGrowthModifier` at `0x2420100` adds a signed Q8
fraction to the city's persistent adjustment. Overall growth includes that
field plus any supplied `city_modifier_q8`. Supply only adjustments that the
city has yet to accumulate.

## Definition inputs

Growth and production can borrow one array of project definitions.
`ProjectDefinition` aliases `GameCore::Definition::Project`. Set `.while_active` by name
for a growth-only row. The queue reads the base project fields from this same
row. Supplied prerequisite pointers and nonempty reference collections take
precedence over the compact indices and spans. Populate collection indices on
the referenced rows and keep the targets alive through all queries.
`model` still supplies the resolved cost progression enum independently of the
raw model hash. The base building prerequisite and the XP2 building requirement
apply at different stages of admission.

`BuildingDefinition::BindXP2` copies the two flood barrier cost factors and
the coastal flooding and reactor flags from an initialized `GameCore::Definition::Building_XP2`.
The definition's pillage flag is independent of the city's current damage.
The resource and StartEra catalogs use dense rows. Their `At` queries accept
only positions, and `GrowthPlots::FindIndex` returns the matched resource's
stored collection index. These lookups and the production bindings have
synthetic tests. Database resolution and live engine comparisons for the new
accessors remain outside those tests.

## Evidence and calculation

The addresses below are RVAs in Linux `libGameCore_XP2.so`, Steam build
15296837, SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
The stock rules come from
`c6-re/artifacts/linux-granary-growth/native-1/rules/gameplay.sqlite`,
SHA-256 `c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e`.
The city production fixture below has the same gameplay database.

| Step | Linux RVAs | Behavior |
|---|---|---|
| Food surplus | `0x288a790`, `0x2be3380` | Subtract two food per citizen from the Q8 food yield. |
| Amenities and happiness | `0x288aff0`, `0x2be31c0`, `0x2be3420` | With amenities enabled, demand is population divided by two rounded up. The first inclusive range in `Happinesses` containing net amenities minus demand determines happiness. |
| Happiness growth | `0x288ae70`, `0x2be3500` | Return the signed growth percentage in Q8, or zero for a missing definition. A Happy city gets 2560, equivalent to ten percentage points. |
| Other growth | `0x288aeb0`, `0x2b2be90` | Convert the `StartEras.GrowthRate` integer to float, multiply by `0.01f`, convert to Q8 and add the city's Q8 adjustment. |
| Housing | `0x288af70`, `0x288ab20`, `0x2be33a0` | Clamp total housing to at least zero, then subtract population. Surplus below −4 stops growth. From −4 through 0 the multiplier is one quarter, at 1 it is one half and above 1 it is one. |
| Loyalty | `0x2874ab0`, `0x288af10` | Use whole loyalty to select `LoyaltyLevels.GrowthChange`. The factors for 0–25, 26–50, 51–75 and 76–100 are 0, 0.25, 0.75 and 1. No matching level gives 1. |
| Overall growth | `0x288a810` | Start at 256, add the Q8 happiness percentage divided by 100 and add other growth. Return zero for a negative sum. Multiply by housing and then loyalty. This path never calls the separate occupation getter at `0x288b040`. |
| Apply food | `0x288a2b0`, `0x288a900` | Multiply only a positive surplus by overall growth. Pass every result, including zero and unscaled deficits, to `AddGrowth`. |
| Threshold and speed | `0x2be3230`, `0x2be3300` | Scale the Q8 threshold by the game speed cost multiplier before extracting its integer part. Crossing the threshold consumes the old threshold before population increases. Starvation uses the reduced population's threshold plus the full deficit. |

Fixed-point products at `0x1fceb20` and `0x1fe2590` widen to 64 bits and discard
eight low bits after **each** product. A factor of 294 with one-quarter housing
and three-quarter loyalty becomes 73 and then 54. Combining the two factors
before rounding would give 55. Division at `0x1fe55e0` truncates toward zero,
so −15 percent contributes −38 Q8. Float conversion at `0x1fceb70` floors
the whole part and truncates the nonnegative fraction. Integer extraction
at `0x1fccdb0` uses an arithmetic shift. Food subtraction at `0x1fe4aa0`,
addition at `0x1fe5330` and fixed-point products retain the low 32 bits
before the next comparison. A wrapped negative additive modifier clamps
to zero. A wrapped negative **food change** can cause starvation. The speed
adjustment saturates separately at `0x2b9c990`.

## Food sources

`GameCore::City::Growth::ResolveInputs(city, sources, citizens, economic)` queries food,
housing and amenities together. The returned inputs use the usual defaults for
loyalty and other growth modifiers. Refresh these inputs after completion or
assignment changes. The caller owns the worker state and borrowed source rows.
Neither these rows nor the worker array is stored in the game snapshot.

This section describes the food-only projection used by the growth helpers.
The [city yield calculation](city_yield.md) also accepts live plots, regional
buildings and the other yield types. The [function inventory](functions/food.tsv)
links the shared addresses to those expanded implementations and direct tests.

| Query | Linux RVAs | Behavior |
|---|---|---|
| Plot workers | `0x286f480`, `0x286ec00` | Out-of-range indices read as zero and ignore assignments. Add ordinary and forced workers for yield. Checked assignment compares **ordinary** workers to capacity, increments ordinary workers and, away from the center, increments assigned and decrements unassigned. Unchecked assignment skips the capacity test and the decrement. |
| Tiles | `0x2895950` | For each valid plot with a positive combined count, multiply whole owner food by workers and convert to Q8. Missing plots use zero food. The stock fixture has no `Improvement_YieldsOutsideTerritories` rows for the capital pass. |
| Building type | `0x28969f0` | Start with the sum of matching base food rows. If fully powered, add each matching powered row and the city's bonus once per row. Power uses the same flag as entertainment. |
| Owned building and modifiers | `0x2897020`, `0x2896bb0` | Skip absent or pillaged buildings. Add food per elapsed era for positive age, local adjustment and applicable feature change. Multiply by 100 plus the signed percent, narrow to Q8, divide by 100, then add the city-state change. |
| Building sum | `0x2895b60` | Sum signed local contributions in definition order. Regional types are rejected even when absent locally because another city can supply them. |
| Population | `0x2895f50` | For food, multiply the extra Q8 yield per citizen by population. The science, culture and gold branches do not run. |
| Total food | `0x2897270`, `0x2894ee0`, `0x289575a` | Use the uncached yield path. Sum tile, building, population and other base steps. Food skips the non-food happiness and loyalty adjustments. Clamp the summed modifier to at least −100 percent. |
| Attribute value | `0x1fe53a0`, `0x1fe7310` | Multiply base Q8 and percentage Q8 in 64 bits, divide by 25600 toward zero and add the change to the original base. Whole-to-Q8 conversion at `0x1fcdc10` and yield sums retain the low 32 bits. |

Callers supply valid definitions with rows selected for food, map queries, plot
capacity, district and trade contributions, other base steps and the aggregate
city yield modifier. The stock `GlobalParameters` row
`CITY_FOOD_CONSUMPTION_PER_POPULATION` is 2. Consumption follows the yield
modifier and precedes the positive-surplus growth multiplier. City yield
tracking and locked caches are omitted.

## Growth lifetime and ownership

A new `GameCore::City::Growth` starts without a parent, with empty feature appeal, zero
food, adjustments and flags, and all four notification turns at `INT32_MIN`.
The [founding record](found_city.md) binds the city through `Initialize`.
Destroying Growth releases the appeal vector and leaves the city alone.
The constructor and destructor at `0x288a180` and `0x288a250` use a
non-owning parent pointer. Its constructor at `0x2868ff0` writes null and
its destructor at `0x20e2450` immediately returns.

Assignment at `0x28ada90` copies the parent, the feature vector by value,
the stored modifiers, Q8 fields, clocks and counters. The native archive
reset at `0x28ad800` assigns a freshly constructed value. A reset component
needs its parent initialized again. The archive manager itself is outside
this reconstruction. A local value copy uses the same assignment on a
fresh component.

`Record::growth` views the component's own sources. Only `HousingModifiers`
and `AmenityModifiers` within those sources belong to the growth record
written at `0x2889970`. Assignment preserves external query data, including
spans, the live queue, housing per district and the city resource bonus per
local luxury. The city fresh-water flag belongs to Growth and travels with
[city saves](city_stream.md). The water query at `0x288b250` separately
reads the player's bonus.

## Population and citizen assignment

Pass `&effects` as the fourth argument of `DoCityGrowth` or `AddGrowth` to bind
a `PopulationEffects` record for one step. The caller owns its `GameCore::City::Citizens`
component and all referenced plot and yield data. A city bound to a founding
world also sends the shared population signal to [History](history.md), even
when the caller omits these effects. The CLI only updates population and food.
Snapshots exclude workers, growth modifiers and notification clocks.

`AddGrowth` at `0x288a900` subtracts the old threshold before calling
`City::ChangePopulation(+1)`. Subscribers see the carryover before any cap.
After they return, carryover strictly above the new threshold becomes one
whole food less than that threshold. Both population changes go through
`EditCity` at `0x288c5d0` on a bound component. The parent supplies population
and Growth keeps the food. Standalone calculations use their supplied city.
On starvation at population two or above,
`ChangePopulation(-1)` sees negative food. The refill uses the threshold of the
resulting population plus the original delta, floored at zero. Population one
clears the deficit without calling any subscriber.

`ChangePopulation` at `0x2894cf0` rejects a nonpositive result. A zero delta
at positive population still runs the sequence. First store population, then
change the citizen count, invoke religion and dispatch the signal with the
delta. Finally report event `0x10419f1f` with the city ID and **current**
population, read after the signal. The caller can supply an additional signal
handler that runs between the shared signal and the report.

Bind `Record::population_report` to receive the hash, current component ID
and absolute population even when the caller omits `PopulationEffects`.
The scoped observer receives the same ID and population. Standalone cities
use the scoped worker ID. `BroadcastPopulationChange` at `0x288c1c0` reads
the bound city and sends just the report. Its only direct caller in the
pinned binary restores visual state and is excluded. The gameplay path
builds the same event independently after the signal. Neither path draws
RNG directly. Unbound access through `EditCity` or the broadcast raises
a local logic error.

The Granary replay in `tests/Serialization/CityStream.cpp` checks the report payload
against the saved city's ID and population after growth. The number of
reports and subscriber ordering are simulator assertions. The archive
provides city state only.

The simulator checks the supported game speed before writing food.
Exceptions from external handlers propagate with preceding writes intact.

### Growth notifications

After `AddGrowth`, `DoCityGrowth` reads the current turn and checks the
following conditions in order. The first two are mutually exclusive.

| Notification hash | Condition |
|---|---|
| `0xba4af0fb` | The adjusted food change is negative, even at population one. |
| `0x9b27fd19` | The adjusted change is zero and the city does not favor food. This includes a positive surplus reduced to zero and a zero change that still consumed an existing threshold. |
| `0x9efbc217` | Housing now permits less than full growth. |
| `0xffad0d16` | Available amenities now fall below population demand. |

The constructor at `0x288a180` initializes four last-sent turns to the
signed 32-bit minimum. Each check requires the current turn to reach
the corresponding last turn plus ten, with signed 32-bit wrapping.
The city updates that clock before dispatch, even without a subscriber.

Supply the turn number, city ID with owner and a delivery callback through
`GrowthTurn`, the fifth parameter of `DoCityGrowth`, or through
`CityTurnInputs::growth_turn`. The default is turn zero with no delivery.
The bound worker food row supplies focus when present. Otherwise
`GrowthTurn::food_favored` applies. Housing and amenities use the resulting
population. City activation refreshes each supply separately so the second
query can observe a change made by the first callback. Direct callers can
bind the same queries or reuse the initial supply values.

The archived evidence in `c6-re/evidence/linux/native-arena-city-player-profile/`
includes `city_growth.asm`, `city_food.asm`, `city_growthmod.asm` and
`city_entertainment.asm`. Direct disassembly of the pinned library also
establishes the initial clocks, start-era fallback and fixed-point arithmetic.

### Worker queries and effects

Use matching `WorkerInputs::plots` and `GameCore::City::Citizens::plots` in city index order.
Index zero holds the center location. Mark missing plots with `present = false`.
Supply all yield definitions in collection order, including each preference
and numeric yield index. The defaults use food index 0, gold index 2 and
`CITY_NORMAL_PLOT_WORKER_CAPACITY` 1 from the stock Granary rules. Bind
`food_surplus_q8` to read the current city and worker counts and `get_yield`
to read whole plot yields. Both yield paths use the native false flag.
The optional appeal callback runs before each workability check, including
for missing plots. It receives a predicate that accepts a different owning
city by owner or ID. The caller supplies map resolution, appeal effects,
permissions, slot definitions and subscribers.

| Linux RVAs | Behavior |
|---|---|
| `0x286fb30`, `0x286ed70`, `0x286ebc0` | Add the delta to the signed unassigned count. A negative result triggers reallocation. Otherwise try immediate assignment even at zero. Turn assignment always reallocates. Founding assigns a present center without consuming a worker and then reallocates. |
| `0x286ecc0`, `0x286ed80` | Save ordinary counts. Reset the pool to population minus positive forced workers, cap forced counts by capacity and restore the ordinary center to one. If still overcommitted, XP2 exits the release loop after the first positive forced count leaves the pool at or below zero, then clears the remaining deficit. Reassign with immediate reporting disabled. Compare each saved ordinary count with the new **combined** count in index order. |
| `0x286fb50`, `0x286f660` | Reject missing plots, the center, other working cities, wonders and denied terrain or fallout. Query city-owner yields in numeric order until a positive value appears. Reject unworkable improvements. Use normal capacity or a complete, unpillaged district's slots plus signed slots from intact buildings. Any nonzero capacity passes `CanWork`. |
| `0x286f050`, `0x286ff00`, `0x286fbd0` | Read food surplus once before visiting candidates. Round down to whole food, negate and clamp at zero for the deficit. Query every definition for player −1 on workable plots. Food counts toward the target even if disfavored. Other scoring skips disfavored yields, weights gold once and all others twice, and tracks favored and ordinary totals separately. |
| `0x286f4e0`, `0x286ff40`, `0x2870430`, `0x286fb70`, `0x286fbb0` | Requery capacity after scoring. Make one candidate per slot remaining after subtracting both combined workers and forced workers again. For each candidate and available worker count, compare adding the candidate to the previous row at one fewer worker against keeping the prior choice. A trial reaching the food target beats an incumbent below it. Otherwise compare favored then ordinary score, keeping the incumbent on ties. Trace back from the last row. |
| `0x286ec00`, `0x286f2b0` | Recheck capacity and assign in traceback order. Changed counts on valid plots report `0x67001fe1` with city, location, new count and zero. An improvement belonging to the city owner also reports `0x30ae2a3d` when work starts or stops. Typed callbacks distinguish these events. |

The static evidence includes `c6-re/docs/native-arena-citizen-reallocate-yield.md`,
the corresponding Linux evidence directory and direct XP2 disassembly. The
[city function records](functions/cities.tsv) identify the unit tests.
No RNG draws appear in the reconstructed bodies. External callbacks may
have effects of their own.

## Housing and amenity sources

`GrowthSources` borrows the building, plot, district and other query results for
one city. Array storage must remain valid through the calls. The same building
definition supplies housing and entertainment. Use one row per type.

```cpp
const Simulation::Economic economic{100};
const GameCore::Definition::Building_XP2 buildings[] = {
    {.housing = 1, .entertainment = 2, .present = true},  // Palace
    {.housing = 2, .present = true},                      // Granary
};
Simulation::GrowthSources sources{buildings};
sources.housing.fresh_water = true;
Simulation::GrowthInputs inputs{1792, GameCore::City::Growth::GetHousing(sources),
    GameCore::City::Growth::GetAmenities(sources, economic)};
// Eight housing, two amenities before population demand.
```

| Query | Linux RVAs | Behavior |
|---|---|---|
| Housing | `0x288af70`, `0x271a210–0x271a240` | Sum water, buildings, improvements, districts, civics, great people, starting era and great works. Clamp only the final sum to zero. |
| Water and aqueduct | `0x288b250`, `0x288b6c0` | Missing city plot returns zero. Start at 2. Unless suppressed, fresh water or the owner bonus gives 5, otherwise coast gives 3. Any complete intact aqueduct in the six neighbors adds 2 with a minimum result of 6. Apply the water adjustment last. |
| Buildings | `0x288b340` | Include positive housing for each present, unpillaged building. Apply the signed building adjustment even with no buildings. |
| Improvements | `0x288b3f0` | In city plot order, sum positive housing on unpillaged improvements whose working city matches both ID and owner. Divide the whole sum by the **last qualifying** TilesRequired if above one. Add the adjustment after division. |
| Districts and appeal | `0x288b560`, `0x288b7a0` | Start with the separate count times housing per district. For each intact, complete instance with nonzero housing, add its base and the first appeal change whose minimum is met in reference order. Add the district adjustment last. |
| Amenities | `0x288ab70`, `0x271a260–0x271a310`, `0x288bf80` | Add luxury, entertainment, religion and stored contributions, including a separate entertainment adjustment. Subtract city war weariness and player Treasury bankruptcy amenities. Negative results survive. Capability `0xc7762424` gates both supply and demand. Pass `Economic{100, false}` to disable both on Standard speed. |
| Luxuries | `0x288b850`, `0x288c450` | Start with the player's assignment. Optionally count adjacent luxury plots, then add a positive local bonus once per luxury type with positive local count. |
| Entertainment | `0x288b9e0` | Skip types with neither positive base nor positive power bonus. Local buildings must be present and intact. For each regional type take the best intact copy within adjusted range, starting at zero. Include the source city's power bonus when fully powered and the source district's regional extra. Add nonnegative base plus signed extra per eligible district type, then active project amenities. |
| Project | `0x2854d00`, `0x288c780` | Read the live queue front. A project contributes only when its definition exists and AmenitiesWhileActive has a value. Zero and negative values are valid. |
| Religion | `0x288beb0` | When threshold and bonus are positive, add the bonus to the stored amount once per religion meeting the follower threshold. |

The queries narrow signed sums to 32 bits at return and before signed division,
comparisons or clamping. All housing and amenity amounts are whole points.
The queries consume no RNG and leave their inputs untouched. The Linux source
observations include `c6-re/evidence/linux/granary-turn-source.asm`,
`native-arena-city-player-profile/city_{amenities,entertainment}.asm` and
`native-arena-gpp-zero-happiness/luxury-ring-visitor.asm` under the same evidence
directory. Direct inspection of the XP2 binary supplied the remaining branches.

### Live contributions

Supply `AmenitySources::projects` in project index order. City activation
binds its own build queue. Direct queries use `AmenitySources::queue`.
Regional rows refer to the building plot's distance from the receiving city.
An absent or pillaged copy contributes nothing. With no district on the
source plot, both regional extras are zero and source power still applies.
Supply a zero power bonus for a missing XP2 building row.

Pass the same `GrowthPlots` through `housing.area` and `amenities.area` to
query improvements and luxuries on the map. This view borrows the founding
record and plot array, the plot yield rules and the housing values by
improvement type. Keep the player slots, city roster, plot arrays and
definitions aligned. Each query reads the current state. An omitted binding
uses the corresponding resolved rows or counts.

- `0x2143460` and `0x2a41d20` resolve the working city from the plot owner and
  working ID. Resolution uses the owner's recycled city slot, then the caller
  compares the returned city's full ID. Housing also checks its owner.
- The ring visitor at `0x288c450` counts each raw luxury plot at radius one,
  including hidden, foreign and pillaged copies. Resource class hash
  `0xa9f06a65` selects a luxury. The local count at `0x28c68f0` scans the
  city's full radius including the center, compares only the working city's
  ID, and asks the receiving owner's visibility rules. The bonus requires
  any intact improvement. It applies once per qualifying type.
- Set `amenities.city_id` and bind the owner's `resources` for current
  [luxury assignments](luxury.md) and `diplomacy` for [weariness](diplomacy.md).
  At `0x288bf80` and `0x2aaebc0` every matching city row contributes, including
  signed duplicates. Distribution of player weariness into these rows remains
  external. Bind `treasury` for current bankruptcy penalties at `0x271a2d0`.
- Bind `faith` and `religion_types` for live follower queries in definition
  order. The city demand wrapper at `0x288bfe0` reads current population
  before asking the economic rules. Happiness calls those rules directly.

The [growth function records](functions/growth.tsv) list the gameplay
getters, modifier changes and direct checks. The stored contributions at
`0x271a210` through `0x271a310` are signed values on gameplay objects. The
nearby `Cache::City::Growth` accessors have separate addresses. Existing
[founding](found_city.md) methods update the two era fields. The housing
and amenity change methods wrap at 32 bits. Both fresh water suppression and
adjacent luxury counting require a positive counter. At `0x24214c0` the
suppression change always adds one, including for zero or negative arguments.
The adjacent luxury change at `0x241f9b0` adds its signed argument.

The stock `CITY_GROWTH_OCCUPATION_MULTIPLIER` is 0.0 in the Granary database.
`0x288b040` converts that parameter directly to Q8 with the low byte of
the scaled fractional part. The getter has no city occupation test.

## Growth and power effects

The [effect records](functions/growth_effects.tsv) map the Linux XP2 methods
to direct checks in `tests/GameEffects/Effects/Growth.cpp`. The host resolves definition
indices, numeric arguments in signed Q8 and subject interfaces. It also
controls modifier lifetimes and supplies population and power subscribers.
The effects write the same city, player and district components used for
growth, founding, conquest, regional bonuses and power recalculation.

Bind `UnitTraining::population_source` to the record that owns the training
city to read current settler and per-unit population modifiers. In XP2 the
purchase path checks the per-unit adjustment before the settler cost. Normal
production does this after the cost. Unbound training uses the existing
standalone fields.

Several effects have observable behavior on removal.

- Growth converts the signed whole percent to a float fraction separately
  on each path. Adding and removing 10 percent changes stored growth by
  +25 and −26 Q8 units.
- City entertainment changes the counter even though both calls return false.
  The lake wonder counts its own tile and all six neighboring lake tiles.
  Its removal returns false without changing the counter.
- Fresh water suppression passes opposite deltas to a callee that increments
  on both calls. The conquest percentage setter ignores the removal value of zero.
- Happiness yield removal forwards the original percentage. Positive values
  leave the row in the shared city happiness list.

These effect checks use synthetic state and expectations from the pinned
Linux XP2 disassembly. The archived Granary and Tobacco fixtures below cover
growth inputs and totals independently of these modifier calls.

## Forecasts

`GetTurnsUntilGrowth` at `0x288ac90` returns −1 for a nonpositive surplus or
nonpositive adjusted rate. Otherwise it divides the food still needed by the
adjusted rate. `GetTurnsUntilStarvation` at `0x288ada0` returns −1 without a
deficit or at population one. With a deficit and no food stored it returns
one. Otherwise it divides stored food by the magnitude of the deficit.

Both forecasts first truncate the quotient to Q8 and then take its ceiling
at `0x20de330`. For example, one Q8 tick remaining at a rate of 512 ticks per
turn produces a zero-turn estimate. The estimates do not simulate future turns.
A deficit that exactly empties the store leaves the population intact until a
subsequent deficit takes food below zero.

## Checks and limits

- The neutral case in `tests/GameCore/City/Growth.cpp` uses the archived native observations
  at `c6-re/artifacts/linux-city-production/frozen-0308dce/source/artifacts/native-city-production-1/action/city-batch.jsonl`.
  Food yield 1024, population 1, housing 6 and two amenities give 512 surplus,
  Content happiness and a multiplier of 256. The player record changes by a
  single byte consistent with stored food going from 0 to 512. The archived
  18-byte random records before and after growth are identical. This check
  establishes neither callback behavior nor a complete RNG inventory.
- The existing carryover test follows the food and population endpoints in
  `c6-re/artifacts/linux-granary-growth/native-1/action/granary-turn-*.json`.
  In `tests/GameCore/Game/Instance.cpp`, the stock `Buildings` and `Building_YieldChanges`
  rows supply Palace housing 1 and entertainment 2, Granary housing 2 and food
  1. The test follows the order in `c6-re/evidence/linux/granary-turn-source.asm`
  at `0x28c8f64` and `0x28c8f74`, activating production before growth.
  [Building completion](production.md#ordinary-building-completion) moves
  the Granary from construction on plot 502 to an intact building there in
  era 0. Before each growth query the fixture reads ownership, pillage and
  creation era from `GameCore::City::Buildings` for the Palace and Granary. This connection
  is local to the test. The game snapshot still excludes building records.
  Fresh water, a two-food center, two selected two-food plots and otherwise
  neutral sources are fixture assumptions consistent with the totals. Before
  completion the test checks yield 1024 and surplus 512. The inferred yield
  just before growth is 1280, an intermediate value absent from the capture.
  After worker assignment the recorded yield is 1792 and surplus 768.
  The game test supplies the worker choice. In `tests/GameCore/City/Growth.cpp`,
  `CheckPopulationEffects` instead runs selection using the assumed two-food
  plots and the Granary contribution. It matches both food endpoints and
  the recorded population. These totals do not identify the native plot
  selection or validate subscriber effects.
  The test checks stored food 3839→767→1535, population 1→2→2 and housing
  6→8→8, including building housing 1→3. It supplies the next order and
  production rates of 1024 and 1280 Q8. With neutral production modifiers,
  the second rate follows from the recorded Monument progress of 2303 Q8
  less the first round's 1023 Q8 overflow. In the same capture's final
  `action/after-player-0-0.bin`, bytes at offsets 7797 and 8673 following
  Monument hash `0x874bf3a0` give progress 2303 and construction plot 502.
  These offsets are specific to this fixture.
- The Tobacco records at `c6-re/artifacts/linux-plantation-luxury/native-1/action/plantation-{before-build,after-build,after-round}.json`
  give assigned luxuries 1→2 for both cities. With Palace entertainment in the
  first city, amenities match 3→4 and 1→2. The tests supply the recorded
  assignments. The separate [luxury](luxury.md) checks exercise allocation.
  `CheckLiveAmenities` in `tests/GameCore/City/Growth.cpp` uses a synthetic allocation,
  treasury penalty, religion changes and weariness rows through a growth
  step. `CheckGrowthPlots` exercises a wrapping map with mixed working cities,
  visibility and pillage. Both checks use instruction-derived expectations.
- `CheckGrowthRates`, `CheckGrowthNotifications`, `CheckEntertainment` and
  `test_growth_activation` use instruction-derived expectations. No live
  engine run was made for these cases. Consumption, demand and growth
  thresholds accept signed 32-bit inputs. Demand wraps before dividing and
  clamps to zero. Thresholds use host `powf` with the XP2 Q8 conversion.
  The five supported speeds remain 50, 67, 100, 150 and 300 percent. The CLI
  requires positive population and nonnegative initial food, and rejects
  overflowing food additions. The native arithmetic wraps.
- Callers still supply initialized map layers, water flags, district counts,
  regional copies with distances, power, project definitions and stored adjustments.
  The map queries assume dense resource indices and unique type hashes. Missing
  adjacent resource definitions and missing housing rows for intact improvements
  raise input errors. Loyalty changes and effect lifetimes remain external. Religion changes, signal subscribers and event
  delivery require callbacks. The host handles growth notification delivery.
