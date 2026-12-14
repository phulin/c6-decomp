# City loyalty during activation

The Linux XP2 city activation manager at `0x28c8f50` calls
`CulturalIdentity::DoTurnActivate` at `0x28737e0`. The implementation in
[CulturalIdentity.cpp](../src/GameCore/City/CulturalIdentity.cpp) uses the [map](geometry.md) to visit
cities in ring order and borrows the [growth](growth.md) city's current
population and food stock. It takes no random stream. The direct tests
and native addresses are in [identity.tsv](functions/identity.tsv).

The player view carries the fourteen loyalty fields initialized by
`PlayerCulturalIdentity` alongside separate roster inputs. A city binds its
population record at construction and calls `Initialize` with the supplied
starting loyalty, defaulting to 100. Pressure records borrow a stable city
in place of the native city ID. Copy and move retain that reference and
the four signed Q8 contributions in both records.

The city’s separate `City::CulturalIdentity` archive registers fourteen
fields at `0x2872620`. Initialization marks all fourteen dirty. During
city construction the [parent archive](city_state.md) registers power
immediately after this nested archive. Release reverses that order.
At `0x2872de0` the last field released is loyalty. Standalone snapshots
bind their own values without subscribing to the live observer.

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

## City lifetime and site forecasts

A founding record binds the population and food component by reference.
Creation initializes loyalty from the transfer world's LOYALTY_START,
defaulting to 100 without a binding. The initializer at `0x2872bb0`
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

`Simulation::CityTransfer::World::RefreshViews` binds the founding map's coast,
continent and plot owner queries unless supplied explicitly. It reads
starting populations and each available city manager's home continent
and extra population. Refresh after roster or rule changes.
The supplied `c6-re/evidence/linux/trade-war-known-city-source.json`
identifies the read-only location and ratio queries. Direct tests use
the pinned disassembly and synthetic occupied and vacant plots.

## Player state and effects

The [player identity view](../include/GameCore/City/CulturalIdentity.hpp) borrows its parent.
Initialize assigns the parent and archive ID (component type `0x2b`, instance
zero) before resetting the fourteen integer and Q8 variables. Reset leaves
the supplied world inputs, parent and archive ID intact. Uninitialize sets
the archive ID to `0xffffffff` and preserves the variables and parent.
The transfer manager initializes new roster entries for players with a
matching ID and keeps existing effects through roster changes. Synthetic
entries may have no parent. Only call GetPlayer on a bound entry.
The citizen rate reads property `0xdee04aee` from the parent on each
query, with zero for a missing property. Unbound views use `excess_score`.

The [effects](../include/GameEffects/Effects/CulturalIdentity.hpp) accept resolved arguments.
Numeric inputs use signed Q8 and default to zero. The Linux AsInt at
`0x1fccdb0` shifts right eight bits, so a raw value of -1 becomes -1 whole
unit. The tests cover this distinction for negative modifiers.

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

Bind `Context::routes` to the live trade manager. The transfer manager
binds each owned city's `trade_city` during RefreshViews. With both inputs
the city visits active outgoing routes and compares destination owners.
Otherwise it reads the supplied `outgoing_destinations` list.

The [effect records](functions/identity_effects.tsv) and
[player records](functions/identity.tsv) identify the XP2 disassembly
and direct tests. These paths consume no gameplay random values.
Tests use synthetic inputs. Effect dispatch, argument lookup, archive
tracking, persistence and player lifecycle scheduling remain external.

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
The caller supplies resolved district, governor, religion, project,
building, diplomatic and policy inputs. The `loyalty_level` callback
defaults to the stock `GameCore::City::Growth::GetLoyaltyLevel` query for the updated
Q8 loyalty. The event, notification and signal hooks represent subscribers.
The transfer manager replaces the old city with a freshly initialized record.
Tests cover normal game ranges, with valid coordinates for occupied cities
and nonnegative radii.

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
