# City loyalty during activation

The Linux XP2 city activation manager at `0x28c8f50` calls
`CulturalIdentity::DoTurnActivate` at `0x28737e0`.

The city’s separate `City::CulturalIdentity` archive registers fourteen
fields at `0x2872620`. Initialization marks all fourteen dirty. During
city construction the [parent archive](city_state.md) registers power
immediately after this nested archive. Release reverses that order.
At `0x2872de0` the last field released is loyalty.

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
* Signal, change event and trend update
  follow that write. Zero delta skips all three and preserves the previous
  delta and pending player. Ordinary activation then reads the loyalty
  level. Always-loyal cities instead fill to maximum and reset the trend.
  Both paths recalculate the trend again and can notify the owner when
  a decline starts or loyalty crosses the quarter threshold.

## City lifetime and site forecasts

The initializer at `0x2872bb0`
resets the archive fields, including the last loss notification turn to
`INT32_MIN`. Reinitialization leaves the trend and turns untouched.
The field names come from the constructor at `0x2872620`.
Uninitialize at `0x2872ea0` clears the transfer and martial law targets
and the loyalty level before slot release. The two governor pressure
archive fields are distinct from the current governor assignment.

`CalculateLoyaltyPerTurnAtPlot` treats the prospective owner as founder
for the coastal home-continent check. Otherwise each living player's
location contribution includes capital distance, nearby governors,
Great Works and wonders. Only the owner adds domestic ownership and
the Free Cities or city-state term. The forecast subtracts foreign
contributions before adding the citizen pressure ratio. Its boolean
argument changes the side credited for a city already on the queried
plot. The existing city keeps its actual owner, components and loyalty.
The forecast passes no liberator and includes no assigned governor bonus,
occupation, religion, route, happiness or city-specific modifier term.

Refresh after roster or rule changes.

## Player state and effects

Uninitialize sets
the archive ID to `0xffffffff` and preserves the variables and parent.
The transfer manager initializes new roster entries for players with a
matching ID and keeps existing effects through roster changes. Only call GetPlayer on a bound entry.
The citizen rate reads property `0xdee04aee` from the parent on each
query, with zero for a missing property.

Numeric inputs use signed Q8 and default to zero. The Linux AsInt at
`0x1fccdb0` shifts right eight bits, so a raw value of -1 becomes -1 whole
unit.

* Capital radius, martial law, combat and pillage take whole amounts.
  AffectLocal defaults to true. The additional golden age combat amount
  changes regardless of the local or foreign choice. Combat uses the
  winning player's identity from the transfer manager. Pillage uses the
  raider's identity when the context includes that player.
* Coastal loyalty on the home continent and skipping the Free City step
  require positive signed counts. Applying Skip=false, including its default, subtracts one.
  The city AlwaysLoyal flag defaults to false and contributes zero in that
  case. Its change function still updates the trend.
* Domestic trade, per-citizen pressure, nearby Great Works and wonders
  retain the entire Q8 amount. DomesticCities and ForeignCities default
  to false and may both be selected. Both nearby effects return false
  after applying or removing their changes. The separate whole citizen
  bonus per Great Work only affects population pressure if positive.
* City per-turn, age and pressure effects convert whole amounts back to
  Q8 when applied. The one-time loyalty grant uses the full Q8 amount,
  changes loyalty and returns false. Its removal does nothing.

## Inputs and evidence

Difficulty property `0xdaee0b65` and
player property `0xdee04aee` enter as the Free City population multiplier
and excess score. An absent difficulty row contributes no foreign Free
City population. No player culture means no dominance bonus.

Food yield and amenities callbacks enable the growth queries for starvation
and happiness. Omitting them assumes no starvation and content citizens. The `loyalty_level` callback
defaults to the stock `GameCore::City::Growth::GetLoyaltyLevel` query for the updated
Q8 loyalty.
The transfer manager replaces the old city with a freshly initialized record.

The source of control flow is the pinned Linux XP2 shared object identified
in [HANDOFF.md](../HANDOFF.md), with names checked against the local
inventory. The defaults use the expansion global parameter and happiness
definitions, with the XP2 occupation overrides. Fixed multiplication,
division, float assignment and percentage scaling were checked at
`0x1fceb20`, `0x1fe55e0`, `0x1fceb70` and `0x1fe7310`.
The local Linux research probe `native/linux/small_fixture_governor.h`
records governor pressure 8 and loyalty 25600 before and after establishment
in `artifacts/linux-governor-appointment/native-3/action/round-{1,5}-governor.json`. The captures do not establish the pressure breakdown or
the requested delta.
