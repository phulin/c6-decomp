# City growth in Gathering Storm

`GameCore::City::Growth::DoCityGrowth` updates population and stored food.
Food and loyalty use signed Q8 values with 256 units per point. Housing
and amenities use whole points.

The lookup at `0x2b2be90` resolves the configured era as an
Era index or hash, then uses that **index** to find a StartEra. The second
lookup at `0x28e5c10` accepts an in-range index before looking for a matching
type hash. No matching StartEra gives one percent. A present zero rate stays
zero.

`GameCore::City::Growth::ChangeOtherGrowthModifier` at `0x2420100` adds a signed Q8
fraction to the city's persistent adjustment.

## Evidence and calculation

The addresses below are RVAs in Linux `libGameCore_XP2.so`, Steam build
15296837, SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
The stock rules come from
`c6-re/artifacts/linux-granary-growth/native-1/rules/gameplay.sqlite`,
SHA-256 `c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e`.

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

The returned inputs use the usual defaults for
loyalty and other growth modifiers. Refresh these inputs after completion or
assignment changes.

The [city yield calculation](city_yield.md) also accepts live plots, regional
buildings and the other yield types.

| Query | Linux RVAs | Behavior |
|---|---|---|
| Plot workers | `0x286f480`, `0x286ec00` | Out-of-range indices read as zero and ignore assignments. Add ordinary and forced workers for yield. Checked assignment compares **ordinary** workers to capacity, increments ordinary workers and, away from the center, increments assigned and decrements unassigned. Unchecked assignment skips the capacity test and the decrement. |
| Tiles | `0x2895950` | For each valid plot with a positive combined count, multiply whole owner food by workers and convert to Q8. Missing plots use zero food. |
| Building type | `0x28969f0` | Start with the sum of matching base food rows. If fully powered, add each matching powered row and the city's bonus once per row. Power uses the same flag as entertainment. |
| Owned building and modifiers | `0x2897020`, `0x2896bb0` | Skip absent or pillaged buildings. Add food per elapsed era for positive age, local adjustment and applicable feature change. Multiply by 100 plus the signed percent, narrow to Q8, divide by 100, then add the city-state change. |
| Building sum | `0x2895b60` | Sum signed local contributions in definition order. |
| Population | `0x2895f50` | For food, multiply the extra Q8 yield per citizen by population. The science, culture and gold branches do not run. |
| Total food | `0x2897270`, `0x2894ee0`, `0x289575a` | Use the uncached yield path. Sum tile, building, population and other base steps. Food skips the non-food happiness and loyalty adjustments. Clamp the summed modifier to at least −100 percent. |
| Attribute value | `0x1fe53a0`, `0x1fe7310` | Multiply base Q8 and percentage Q8 in 64 bits, divide by 25600 toward zero and add the change to the original base. Whole-to-Q8 conversion at `0x1fcdc10` and yield sums retain the low 32 bits. |

The stock `GlobalParameters` row
`CITY_FOOD_CONSUMPTION_PER_POPULATION` is 2. Consumption follows the yield
modifier and precedes the positive-surplus growth multiplier.

## Growth lifetime and ownership

A new `GameCore::City::Growth` starts without a parent, with empty feature appeal, zero
food, adjustments and flags, and all four notification turns at `INT32_MIN`.
Destroying Growth releases the appeal vector and leaves the city alone.
The constructor and destructor at `0x288a180` and `0x288a250` use a
non-owning parent pointer. Its constructor at `0x2868ff0` writes null and
its destructor at `0x20e2450` immediately returns.

Assignment at `0x28ada90` copies the parent, the feature vector by value,
the stored modifiers, Q8 fields, clocks and counters. The native archive
reset at `0x28ad800` assigns a freshly constructed value. A reset component
needs its parent initialized again. A local value copy uses the same assignment on a
fresh component.

Only `HousingModifiers`
and `AmenityModifiers` within those sources belong to the growth record
written at `0x2889970`. The city fresh-water flag belongs to Growth and travels with
[city saves](city_stream.md). The water query at `0x288b250` separately
reads the player's bonus.

## Population and citizen assignment

Snapshots exclude workers, growth modifiers and notification clocks.

`AddGrowth` at `0x288a900` subtracts the old threshold before calling
`City::ChangePopulation(+1)`. Subscribers see the carryover before any cap.
After they return, carryover strictly above the new threshold becomes one
whole food less than that threshold. Both population changes go through
`EditCity` at `0x288c5d0` on a bound component.
On starvation at population two or above,
`ChangePopulation(-1)` sees negative food. The refill uses the threshold of the
resulting population plus the original delta, floored at zero. Population one
clears the deficit without calling any subscriber.

`ChangePopulation` at `0x2894cf0` rejects a nonpositive result. A zero delta
at positive population still runs the sequence. First store population, then
change the citizen count, invoke religion and dispatch the signal with the
delta. Finally report event `0x10419f1f` with the city ID and **current**
population, read after the signal.

`BroadcastPopulationChange` at `0x288c1c0` reads
the bound city and sends just the report. Its only direct caller in the
pinned binary restores visual state and is excluded. The gameplay path
builds the same event independently after the signal. Neither path draws
RNG directly.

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
signed 32-bit minimum.
The city updates that clock before dispatch, even without a subscriber.

The archived evidence in `c6-re/evidence/linux/native-arena-city-player-profile/`
includes `city_growth.asm`, `city_food.asm`, `city_growthmod.asm` and
`city_entertainment.asm`. Direct disassembly of the pinned library also
establishes the initial clocks, start-era fallback and fixed-point arithmetic.

### Worker queries and effects

Index zero holds the center location. Mark missing plots with `present = false`. The defaults use food index 0, gold index 2 and
`CITY_NORMAL_PLOT_WORKER_CAPACITY` 1 from the stock Granary rules.

| Linux RVAs | Behavior |
|---|---|
| `0x286fb30`, `0x286ed70`, `0x286ebc0` | Add the delta to the signed unassigned count. A negative result triggers reallocation. Otherwise try immediate assignment even at zero. Turn assignment always reallocates. Founding assigns a present center without consuming a worker and then reallocates. |
| `0x286ecc0`, `0x286ed80` | Save ordinary counts. Reset the pool to population minus positive forced workers, cap forced counts by capacity and restore the ordinary center to one. If still overcommitted, XP2 exits the release loop after the first positive forced count leaves the pool at or below zero, then clears the remaining deficit. Reassign with immediate reporting disabled. Compare each saved ordinary count with the new **combined** count in index order. |
| `0x286fb50`, `0x286f660` | Reject missing plots, the center, other working cities, wonders and denied terrain or fallout. Query city-owner yields in numeric order until a positive value appears. Reject unworkable improvements. Use normal capacity or a complete, unpillaged district's slots plus signed slots from intact buildings. Any nonzero capacity passes `CanWork`. |
| `0x286f050`, `0x286ff00`, `0x286fbd0` | Read food surplus once before visiting candidates. Round down to whole food, negate and clamp at zero for the deficit. Query every definition for player −1 on workable plots. Food counts toward the target even if disfavored. Other scoring skips disfavored yields, weights gold once and all others twice, and tracks favored and ordinary totals separately. |
| `0x286f4e0`, `0x286ff40`, `0x2870430`, `0x286fb70`, `0x286fbb0` | Requery capacity after scoring. Make one candidate per slot remaining after subtracting both combined workers and forced workers again. For each candidate and available worker count, compare adding the candidate to the previous row at one fewer worker against keeping the prior choice. A trial reaching the food target beats an incumbent below it. Otherwise compare favored then ordinary score, keeping the incumbent on ties. Trace back from the last row. |
| `0x286ec00`, `0x286f2b0` | Recheck capacity and assign in traceback order. Changed counts on valid plots report `0x67001fe1` with city, location, new count and zero. An improvement belonging to the city owner also reports `0x30ae2a3d` when work starts or stops. Typed callbacks distinguish these events. |

The static evidence includes `c6-re/docs/native-arena-citizen-reallocate-yield.md`,
the corresponding Linux evidence directory and direct XP2 disassembly.
No RNG draws appear in the reconstructed bodies.

## Housing and amenity sources

Array storage must remain valid through the calls.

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
directory.

### Live contributions

Supply a zero power bonus for a missing XP2 building row.

- `0x2143460` and `0x2a41d20` resolve the working city from the plot owner and
  working ID. Housing also checks its owner.
- The ring visitor at `0x288c450` counts each raw luxury plot at radius one,
  including hidden, foreign and pillaged copies. Resource class hash
  `0xa9f06a65` selects a luxury. The local count at `0x28c68f0` scans the
  city's full radius including the center, compares only the working city's
  ID, and asks the receiving owner's visibility rules. The bonus requires
  any intact improvement. It applies once per qualifying type.
- At `0x288bf80` and `0x2aaebc0` every matching city row contributes, including
  signed duplicates. Bind `treasury` for current bankruptcy penalties at `0x271a2d0`.
- The city demand wrapper at `0x288bfe0` reads current population
  before asking the economic rules. Happiness calls those rules directly.

The stored contributions at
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

In XP2 the
purchase path checks the per-unit adjustment before the settler cost. Normal
production does this after the cost.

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

## Forecasts

`GetTurnsUntilGrowth` at `0x288ac90` returns −1 for a nonpositive surplus or
nonpositive adjusted rate. Otherwise it divides the food still needed by the
adjusted rate. `GetTurnsUntilStarvation` at `0x288ada0` returns −1 without a
deficit or at population one. With a deficit and no food stored it returns
one. Otherwise it divides stored food by the magnitude of the deficit.

Both forecasts first truncate the quotient to Q8 and then take its ceiling
at `0x20de330`. For example, one Q8 tick remaining at a rate of 512 ticks per
turn produces a zero-turn estimate.
A deficit that exactly empties the store leaves the population intact until a
subsequent deficit takes food below zero.

## Evidence

- At `0x28c8f64` and `0x28c8f74`, production activates before growth. See `c6-re/evidence/linux/granary-turn-source.asm`.
  [Building completion](production.md#ordinary-building-completion) moves
  the Granary from construction on plot 502 to an intact building there in
  era 0. The game snapshot still excludes building records. The inferred yield
  just before growth is 1280, an intermediate value absent from the capture.
  After worker assignment the recorded yield is 1792 and surplus 768. With neutral production modifiers,
  the second rate follows from the recorded Monument progress of 2303 Q8
  less the first round's 1023 Q8 overflow. In the same capture's final
  `action/after-player-0-0.bin`, bytes at offsets 7797 and 8673 following
  Monument hash `0x874bf3a0` give progress 2303 and construction plot 502.
- The Tobacco records at `c6-re/artifacts/linux-plantation-luxury/native-1/action/plantation-{before-build,after-build,after-round}.json`
  give assigned luxuries 1→2 for both cities. With Palace entertainment in the
  first city, amenities match 3→4 and 1→2. `CheckGrowthPlots` exercises a wrapping map with mixed working cities,
  visibility and pillage.
- Consumption, demand and growth
  thresholds accept signed 32-bit inputs. Demand wraps before dividing and
  clamps to zero. Thresholds use host `powf` with the XP2 Q8 conversion.
  The five supported speeds remain 50, 67, 100, 150 and 300 percent. The native arithmetic wraps.
- The map queries assume dense resource indices and unique type hashes. Missing
  adjacent resource definitions and missing housing rows for intact improvements
  raise input errors. Religion changes, signal subscribers and event
  delivery require callbacks.
