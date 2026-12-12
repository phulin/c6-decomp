# City loyalty during activation

The Linux XP2 city activation manager at `0x28c8f50` calls
`CulturalIdentity::DoTurnActivate` at `0x28737e0`. The implementation in
[identity.cpp](../src/identity.cpp) uses the [map](geometry.md) to visit
cities in ring order and borrows the [growth](growth.md) city's current
population and food stock. It takes no random stream. The direct tests
and native addresses are in [identity.tsv](functions/identity.tsv).

## Order and arithmetic

* A Free City accumulates each eligible major's pressure from cities, then
  governors, Great Works and wonders. Each addition floors the stored
  amount at zero. A rejection zeroes the row and blocks additions.
* The owner's per-turn identity includes occupation, starvation, domestic
  trade, the assigned governor, happiness, religion, influence tokens,
  modifiers and owner type. Original and pre-occupation owners can also
  have contributions. Each living player's identity includes capital
  radius and nearby governors, Great Works and wonders. Subtract every
  other player's amount from the owner's before adding the citizen ratio.
* Citizen pressure uses signed Q8. The effective citizen count can include
  Great Works. Cultural dominance scales the amount before the distance
  factor. At three tiles with a ten-tile cutoff that factor is 179/256.
  The four terms for a city are ownership, population, age and modifiers.
  Divide the higher side by the lower, clamp the ratio and interpolate
  loyalty, truncating each fixed division toward zero. The stock range
  is 1 to 3 for the ratio and 0 to 20 for the magnitude. A single side
  gets the full magnitude. The sign favors the larger side.
* A nonzero change stores the requested delta even when the resulting
  loyalty is clamped. At zero, an ordinary city totals current pressure
  by major. The first positive leader in manager order wins ties. If the
  leader lacks the ability to bypass Free Cities, or no major wins, the
  first living Free Cities player is selected if available. A Free City
  uses accumulated totals and requires a unique positive leader.
* The transfer player is pending. Signal, change event and trend update
  follow that write. Zero delta skips all three and preserves the previous
  delta and pending player. Ordinary activation then reads the loyalty
  level. Always-loyal cities instead fill to maximum and reset the trend.
  Both paths recalculate the trend again and can notify the owner when
  a decline starts or loyalty crosses the quarter threshold.

## Inputs and evidence

Supply living players and cities in manager order, including the receiving
city. Filtered major and Free City iteration assumes their relative order
matches the living player list. Keep pointers to cities, governors, capitals
and optional player culture valid throughout the query. Contacts are read
from the contributing player. Supply symmetric team data. The plot owner
and continent can be resolved by callbacks. The vacant plot branch uses
the supplied starting populations. Difficulty property `0xdaee0b65` and
player property `0xdee04aee` enter as the Free City population multiplier
and excess score. An absent difficulty row contributes no foreign Free
City population. No player culture means no dominance bonus.

Food yield and amenities callbacks enable the growth queries for starvation
and happiness. Omitting them assumes no starvation and content citizens.
The caller supplies resolved district, governor, trade destination,
religion, project, building, diplomatic and policy inputs. The `loyalty_level` callback defaults to the stock
`CityGrowth::GetLoyaltyLevel` query for the updated Q8 loyalty. The event, notification and signal hooks represent
subscribers. Actual transfer, initialization and persistence are outside
this component. Tests cover normal game ranges, with valid coordinates
for occupied cities and nonnegative radii.

The source of control flow is the pinned Linux XP2 shared object identified
in [HANDOFF.md](../HANDOFF.md), with names checked against the local
inventory. The defaults use the expansion global parameter and happiness
definitions, with the XP2 occupation overrides. Fixed multiplication,
division, float assignment and percentage scaling were checked at
`0x1fceb20`, `0x1fe55e0`, `0x1fceb70` and `0x1fe7310`.
The local Linux research probe `native/linux/small_fixture_governor.h`
records governor pressure 8 and loyalty 25600 before and after establishment
in `artifacts/linux-governor-appointment/native-3/action/round-{1,5}-governor.json`.
The tests use these two values as a consistency check with a synthetic
neighborhood. The captures do not establish the pressure breakdown or
the requested delta. All other checks use synthetic inputs and no original
engine run was performed.
