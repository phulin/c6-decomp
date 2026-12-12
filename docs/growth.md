# City growth in Gathering Storm

`CityGrowth::DoCityGrowth(city, inputs, economic)` applies one growth step to the
city's population and stored food. Supply current values after production has
resolved and before the population changes. For example, on Standard speed a
city of population two consumes four food. Five food produced with one spare
housing and Content happiness adds half a food.

```cpp
c6::City city{2, 0};
c6::GrowthInputs inputs{5 * 256, 3, 1};
c6::CityGrowth::DoCityGrowth(city, inputs, c6::Economic{100});
// Population stays at two. Stored food is now 128 in Q8.
```

`GrowthInputs` holds resolved food yield, housing, net amenities, loyalty, the
accumulated city growth adjustment and the starting era growth rate. Defaults
assume full loyalty, zero city adjustment and an Ancient start. Loyalty and food
use signed Q8 units, with 256 units per point. The city adjustment is a Q8
fraction. The starting era rate is a whole percentage. Housing and amenities are
whole points. Existing `AddGrowth` and CLI commands take an already adjusted Q8
delta and remain independent of these inputs.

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
at `0x1fccdb0` uses an arithmetic shift.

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

- The neutral case in `tests/growth.cpp` uses the archived native observations
  at `c6-re/artifacts/linux-city-production/frozen-0308dce/source/artifacts/native-city-production-1/action/city-batch.jsonl`.
  Food yield 1024, population 1, housing 6 and two amenities give 512 surplus,
  Content happiness and a multiplier of 256. The player record changes by a
  single byte consistent with stored food going from 0 to 512. The archived
  18-byte random records before and after growth are identical. This check
  establishes neither callback behavior nor a complete RNG inventory.
- The existing carryover test follows the food and population endpoints in
  `c6-re/artifacts/linux-granary-growth/native-1/action/granary-turn-*.json`.
  The snapshots give post-growth yield and housing. The first step uses the
  observed delta, since the yield at the instant of growth is unavailable there.
- Non-neutral modifiers, rounding boundaries, forecasts and errors have
  instruction-derived unit tests. No live engine run was made for this change.
  The implementation assumes stock amenities are enabled and population is
  between 1 and 1000. It checks for out-of-range food and growth calculations
  before committing city changes. These failures are simulator limits.
- Source aggregation for housing and amenities, food production, loyalty
  changes and effect lifetimes remain external. `ChangePopulation` at
  `0x2894cf0` updates citizens and religion, dispatches a signal and reports an
  event. These callbacks and the notification checks after `0x288a326` are
  omitted. Only food and population are updated here.
