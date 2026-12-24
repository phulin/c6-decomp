# XP2 modifier effect dispatch

The pinned DWARF declaration in `GameEffects_Interfaces.h:220` gives
`GameEffects::IModifierEffect` one vptr and no virtual destructor. The
constructor at 0x2423800 installs the interface table. Its address point
0x3a708f8 has eleven pure slots. The factory owns each product through
the concrete type's shared control block.

| Byte offset | Interface method | BaseEffect target | GrantStrengthPerAdjacentUnitType target |
|---|---|---|---|
| 0x00 | Initialize | 0x2327cd0 | 0x236d2b0 |
| 0x08 | AttachModifier | 0x2327ce0 | 0x236d3e0 |
| 0x10 | DetachModifier | 0x2327cf0 | 0x236d3f0 |
| 0x18 | BeforeUpdate | 0x2327d00 | 0x236d400 |
| 0x20 | AfterUpdate | 0x2327d10 | 0x236d410 |
| 0x28 | Apply | pure | 0x236d420 |
| 0x30 | Remove | 0x2327d20 | 0x236d6a0 |
| 0x38 | SupportsRemove | 0x2327d30 | 0x24348a0 |
| 0x40 | PushTextArguments | 0x2327d40 | 0x236d6b0 |
| 0x48 | GetMetaDataValue, fixed point | 0x2327d50 | 0x236d6e0 |
| 0x50 | GetMetaDataValue, string | 0x2327d60 | 0x236d6f0 |
| 0x58 | Complete destructor added by each subclass | 0x2431c70 | 0x24348b0 |
| 0x60 | Deleting destructor added by each subclass | 0x2430a30 | 0x24348e0 |

The two subclasses independently inherit the interface at offset zero.
Their table address points in `target/graph/slots.tsv` are 0x3a38698 and
0x3a493b8. For the
eight constant or empty overrides it also compares Clang 18 output with
the GNU objdump listing, checks direct calls and verifies argument setup
through the virtual dispatch instruction.

## GrantStrengthPerAdjacentUnitType

The combat factory creates the concrete product through
`EffectFactory<GrantStrengthPerAdjacentUnitType>`. Initialization retains the shared owner, copies the modifier
ID and resolves the amount and unit type once. A retained Apply function keeps the product alive and applies
the original amount after the definition changes. Text formatting at 0x236d6b0 remains pending.

XP2 constructs the interface and installs the concrete vptr at 0x24ef4c0.
Only the string and shared owner are initialized there. At 0x24348b0 the
complete destructor restores the vptr, releases the owner at 0x28 and
destroys the string at 0x10. The deleting entry at 0x24348e0 follows that
cleanup with unsized delete on the original pointer.

The libstdc++ string places
the owner at 0x30. The optimized host control block releases its product at
offset 0x10 through slot 0x58. XP2 libc++ at 0x24ef430 calls the
complete destructor directly for its product at offset 0x18. A separate
delete expression checks slot 0x60.

## Effect lifetime evidence

* BaseEffect construction at 0x243bc60 calls IModifierEffect construction
  and replaces the vptr. The complete destructor returns immediately.
  The abstract deleting entry traps with `ud2`. DoNothing at 0x2430a40
  calls the BaseEffect destructor then passes the original pointer to
  unsized delete. The complete slot aliases 0x2431c70.
* DWARF gives BaseEffect, PlayerEffect, CityEffect and UnitEffect eight
  bytes each. The last three dispatch Apply and Remove through typed slots
  0x68 and 0x70. Their object entry pairs are 0x2370dc0 / 0x2370e00,
  0x235eb40 / 0x235eb80 and 0x2371be0 / 0x2371c20 respectively.
  Their direct DWARF subclass counts are 293, 189 and 140, including
  classes outside the pending destructor set.
* XP2 supplies the owner in EffectParameters at offset 0x18 (constructor
  0x241b760). The player query uses the interface GUID at slot 0x18 and
  dispatches EditPlayer, GetPlayer and GetPlayerId at 0, 8 and 0x10.
  The reconstructed interface subsets cover these calls.

The [effect lifetime records](functions/effect_lifetimes.tsv) cover 792
entries on 725 types. For an implicit destructor the RVA tag is immediately
above the class definition. Where the compiler generates both variants the
tag lists both addresses. They do not implement the XP2 vtable.

It checks member offsets against
DWARF, cleanup order, the vptr store, delete targets and the original pointer.
The 713 factory releases include three virtual complete calls, on
DiplomacySimpleEffect, MapRemoveCliffsInDirection and GrantRouteInRadius.
GrantPlayerSpecificTechBoostGreatPerson has only the eleven interface slots
and a direct nonvirtual destructor. TooltippedTrackedValue is a nonvirtual
helper. AdjustPlayerDiplomaticVP inherits it privately after PlayerEffect.

Typed delete can reduce to a null check and unsized deallocation
when destruction is trivial. The complete and deleting slots for virtual dispatch are
0x58 and 0x60.

The three combat proposal effects with an XP2 owner at 0x28 and modifier
ID at 0x10 retain the owner in the derived effect. DiplomacySimpleEffect owns the
description and both keys. The probe compares each string destructor's
argument with the emitted address of the corresponding field, in DWARF
destruction order. The abstract diplomacy base retrieves the tracker
label through GetEffectNameTextKey.

## Envoy and player bonus dispatch

The constructor records in [envoy orders](functions/envoy_orders.tsv),
[player bonuses](functions/player_bonuses.tsv) and [flat bonuses](functions/trade_grants.tsv)
cover 21 PlayerEffect products. DWARF shows an implicit constructor for each.
The XP2 factory zeroes the product at control block offset 0x18 before calling
the constructor. Nineteen products occupy 16 bytes. Suzerain bonus disabling
uses eight bytes and district pillage uses 32. District pillage initializes a
shared owner at offset eight, assigns it before reading Amount and releases it
before BaseEffect cleanup. The other products retain no modifier object.
The open borders initializer queries the owner with reporting disabled
and saves only the player ID.

The player interface resolves the live subject for each Apply and Remove. A player outside activation can use this same influence
record. Flat bonuses and Great Person favor require the registered Bonuses
and Congress components. Congress owns the archived value that the Great
Person event reads. The other player counters use the player instance.

## Congress dispatch

The [Congress records](functions/congress.tsv) cover 16 PlayerEffect products.
Each XP2 factory zeroes the product at control block offset 0x18. Fourteen
products occupy 16 bytes. The successful resolution refund occupies 24
bytes and AddFavor occupies 32. DWARF and the constructor bodies show
a shared owner at offset 0x10 in AddFavor and a FixedPoint at offset eight
in PlayerSendOutGoldToEmergenciesOfType. The other constructors install
the derived vptr after PlayerEffect construction. All 16 tables dispatch
through PlayerEffect at 0x28 and 0x30 and the typed overloads at 0x68
and 0x70.

They do not
include a live XP2 comparison.

## Diplomacy dispatch

DiplomacyBaseEffect inherits IModifierEffect directly. At the simple effect
address point 0x3a29ae0 the player overloads occupy 0x68 and 0x70. The label and statement gates use 0x80 and 0x90.

Run `python3 -B tools/diplomacy_dispatch.py` to compare the 57 primary
vtables with XP2, including the typed overloads and pending agenda entries.
The comparison normalizes standard library inline namespaces and leaves
destructor aliases to the lifetime check.
Only implemented gameplay products with matching rows and a bound
diplomacy context participate in registry startup.

These checks concern C++ lifetime behavior. They do not verify binary layout,
allocator identity, gameplay dispatch or live engine parity.

## Unit combat, healing and progression

The [unit constructor records](functions/unit_dispatch.tsv) cover 26
UnitEffect products. Each XP2 constructor calls UnitEffect and installs
the derived vptr. The factory clears storage at control block offset 0x18
before construction. GrantHealAfterAction occupies eight bytes and
GrantUnitWithExperience occupies 24. The other 24 products occupy 16
bytes. None retains the definition or owner. AdjustUnitOwner asks the
owner for IPlayerInterface and saves the player ID.

The object slots resolve the current unit before dispatching to the
typed methods. Combat actors and turn processing read the unit's shared
combat state.

XP2 flanking and support removal use a zero comparison at
0x2357810 and 0x235b910. They add one when Percent is zero. Instant
healing returns false even after changing damage.

## Religion dispatch

The [religion](functions/religion_effects.tsv), [religious action](functions/religious_actions.tsv)
and [apostle](functions/apostle_operations.tsv) records cover 24 additional
factory products. Twelve use PlayerEffect, eight use BeliefEffect, two use
UnitEffect and two use BaseEffect directly. The implicit constructors call
the corresponding base constructor and install the derived table. All
stored arguments are scalars. No product needs to retain a definition or
owner after initialization.

BeliefEffect at 0x246b030 derives from BaseEffect. Its table at 0x3a45968
routes the two object calls through 0x235e8b0 and 0x235e8f0. They query
IBeliefInterface, read the belief, founder and religion tuple through
slot zero and dispatch by value at 0x68 or 0x70. The default removal at
0x235e930 returns false. Spread distance, strength and combat loss look up
the founder on the active player roster. The other five products edit the
religion on the active game's registered component. The two condemnation
effects instead take the religion from the definition and ignore the
subject.

These computed checks do not establish live XP2 parity.

## Production dispatch

The [production constructor records](functions/production_effects.tsv)
include 13 PlayerEffect products, seven CityEffect products and both
direct IModifierEffect copy products. Each constructor calls its base and
installs the concrete vptr. At 0x2488a10 XP2 also clears the 24-byte
string at offset eight.
No product in this group retains its owner or definition.

The two copy products query city and player interfaces in that order.
An unresolved city blocks player fallback. The city queue matches tags
by unit name while the player training manager matches them by hash.
The training check removes one copy during the first unit creation signal
and verifies the final count and gameplay RNG state.

The city archives track separate building and wonder completion lists.
Queue grants read the current order and its bound rules. Purchase reads
the owner's treasury and applies progress before charging for it. They exercise the XP2 false returns after successful free buildings
and district registrations.

## Trade dispatch

The [trade constructor records](functions/trade_dispatch.tsv) cover eight
CityEffect products, six PlayerEffect products, GrantRouteInRadius,
AdjustTradeRouteYieldChange and its abstract base TradeRouteEffect.
The constructors call the immediate base and install the derived vptr.
The factory clears each product at control block offset 0x18 before
construction. The road and post grants occupy eight bytes each. The four
plot rate products and the two route products occupy 24 bytes each. The
other nine products occupy 16 bytes. Initialization resolves definition indices,
signed whole amounts and flags without retaining the owner or definition.

TradeRouteEffect queries ITradeRouteInterface and calls EditRoute on every
application and removal. The typed route slots are 0x68 and 0x70. The same
dispatch serves TradeRouteCancel, which resolves the active game trade
component and snapshots the endpoints before cancellation.

The destination bonus
remains stored separately.

## Spy and governor dispatch

The [constructor records](functions/spy_governor_dispatch.tsv) cover
eight UnitEffect, six PlayerEffect and eight GovernorEffect products.
XP2 clears 16 bytes at control block offset 0x18 for twenty products.
AdjustSpyOperationChance and AdjustPlayerCounterSpyYieldAwardPerLevel
use 24 bytes each. Each constructor calls its typed base and installs
the derived vptr. The products own scalar fields only. Both resource
copy effects leave their iNumTokens field unused.

The unit editor at 0x2421030 edits the archived espionage member at
offset 0x8d0. The owner, recycled ID and unit parent
must agree. The operation queue continues to track the active mission
index. Lookup by name and the offensive operation scan use the current
definition repository, which must match the mission collection order.
Player bonuses use the upkeep espionage component. Promotion grants use
the player unit manager's promotion pool and grant roster. Governor
effects resolve the governor on dispatch, then consult its current city
and influence eligibility for token and resource effects.

Player
spy and governor stream checks remove effects against restored state.

## Research, policy slots and Great People

The [constructor records](functions/research_dispatch.tsv) cover 19 XP2
products. Each factory clears 16 or 24 bytes at control block offset 0x18.
None retains the owner or definition. The two random research grants derive
from BaseEffect and query IPlayerInterface at Apply. They inherit Remove
at 0x2327d20. The other products use typed Apply and Remove slots at 0x68
and 0x70.

Research reads the active player's graphs, listeners and gameplay RNG.
Before upkeep the starting roster provides graphs, research listeners and
the policy context for obsolescence after free civics.
Policy effects resolve the player's culture and policy context for each
slot rebuild. Earned boosts use the registered GreatPeoplePoints component.
Unit kill bonuses update the class counters shared with ranged combat.
The two envoy actions use the effect instance's object map and the game's
envoy orders.

## Resource, plot and city yield dispatch

The [construction records](functions/resource_dispatch.tsv) cover 25 factory
products. Seventeen inherit CityEffect, five PlayerEffect and one UnitEffect.
The other two query IPlotInterface directly. ImprovementAdjacency,
RiverAdjacency and AdjustDistrictYieldBasedOnAppeal own their description
strings. AdjustCityYieldPerTerrainType keeps its raw Q8 amount. The other
numeric amounts use the integer conversion during initialization.

Plot yield queries read the owning city's archived terrain and improvement
lists. Its Remove method passes the original signed amount
at 0x23527d5. The adjacent improvement grant visits all six directions and
replaces the property map only after the scan.

These checks do not establish
live XP2 parity.

## Tourism and Rock Band dispatch

The [constructor records](functions/tourism_dispatch.tsv) cover seven
UnitEffect, four CityEffect and four PlayerEffect products plus AdjustCityTourism.
The factory value-initializes twelve 16-byte and four 24-byte products.
Only scalar fields survive initialization. The seven unit effects resolve
the current unit on each call and edit the Rock Band used by concerts.

AdjustCityTourism inherits BaseEffect directly. Its table at 0x3a51308
uses 0x23a3e40 and 0x23a3e80 to query ICityInterface and forward the modifier
ID. City culture appends positive rates and removes every row matching the
source and categories for a negative rate. The city stream stores these rows
and Great Work yield changes. The building effects use the owner’s current
replacement table and the Great Work slots used by production and transfers. The per-work grant also needs
the city's yield rules. XP2 returns false after awarding the yield.

These
checks do not compare against a running XP2 game.

## Diplomatic modifiers and alliances

The [diplomacy records](functions/diplomacy_products.tsv) cover 22 new
constructors. The warmonger multiplier already had a constructor. Fourteen inherit PlayerEffect and retain
only their resolved values. The three timed diplomatic modifiers default
to liberation and preserve the previous source on an unrecognized name.

AllianceEffect at 0x2597930 inherits BaseEffect and occupies eight bytes.
Its object calls at 0x23a9f50 and 0x23a9fd0 query IAllianceInterface, read
the pair once and resolve both players with EditValidPlayer. Two valid
players dispatch to slots 0x68 or 0x70. The eight derived products own
the modifier object at offset eight. The research agreement uses the
game speed on the live relations component. Tourism writes the player
records read by the diplomacy stream.

Shared suzerainty derives directly from BaseEffect. It reads the retained
owner twice through GetAlliance and ignores the subject. Missing alliance
interfaces succeed without changing relations.

## World and player dispatch

The [constructor records](functions/world_dispatch.tsv) cover GameEffect
and 19 concrete products. The GameEffect object slots at 0x2369880 and
0x23698c0 query IGameInterface and dispatch the result of EditGame through
slots 0x68 and 0x70. All five subclasses use the same game interface.
Game properties can change without an archaeology component. The mechanic
trigger owns a LocalizationString at offset eight. Neither this product
nor the two treasury products with a FixedPoint at offset eight retain
their owner.

The unit stream stores the air slot modifier that rebasing reads. The
unit manager stream and movement rules share the player's embark pass
list. The random event tests count damage rolls even for immune
units. The quest test
attaches two commemoration modifiers and removes both when the owner is
destroyed.

## Movement, unit progression and player grants

The [constructor records](functions/movement_grant_dispatch.tsv) cover
eleven UnitEffect, eight PlayerEffect and three CityEffect products.
AddMountainPortal inherits BaseEffect directly and queries IPlotInterface.
Applying a portal skips water and mountain neighbors. Removal skips only
mountains. Both calls return false after changing the route manager.

The build charge product keeps its owner for attach and detach, which
adjust the player's extra charges for future units. Apply and Remove
change the subject's charges through the builder and delayed death paths.
The deferred natural wonder charge product leaves its owner reference
empty. The promotion and improvement products own their definition
vectors and preserve argument order.

Coastal raid operations read the unit's combat modifiers. Feature removal, wonders,
pillaging, goody hut entry and barbarian clans read the affected player's
tables. The city levy requires dismissal and ownership services, and the
terrain, feature and natural wonder awards require a plot and player yield
services.

## Founding, growth, loyalty and culture

The [21 constructors](functions/growth_products.tsv) use the base and fields
from Linux XP2 DWARF. The native constructors install the derived vptr after
the base call. Four products then construct Q8 members. AdjustPopulationFromPlot
starts with an empty shared owner and replaces it on each Initialize. Its
Apply reads the subject plot and the current city slot, independently of
the retained owner. Population callbacks use the city's training component.

Nearby works and wonders, loyalty grants, unit religion on capture and plot
grants can change state and return false. Culture bomb triggers resolve the
current definitions, including collection indices and district flags.

No new
live XP2 gameplay comparison was made.

## City, unit and owner dispatch

The [17 constructor records](functions/city_unit_dispatch.tsv) follow the XP2
factory order in the global initializer. DoNothing is the first registration.
It inherits BaseEffect removal and keeps no owner. The two boost adjustments
and Great Person technology boost query the retained owner even when the
subject differs. The Great Person grant returns false after updating research.
The science victory rate preserves fractional Q8 amounts. The governor title
effect converts to an integer before assigning its fixed-point amount.

City attacks change the allowance and the center district's current count.
District range affects the owning city's combat component. Building support
remaps its saved building type on each application and removal. The permanent
wall attack grant uses the player's unit roster. Cultural identity strength
recomputes the plot's owning city and current identity percentage on removal.

Nested attachments use the current modifier system and canonical objects.
The minor selector needs the leader bonus table on the game's unit services.
Great Person actions require live training or city transfer services.
Emergency spy capture requires a live emergency and espionage service. They do not establish live XP2 parity.

## Trade and religious units

The [16 constructors](functions/trade_religion_dispatch.tsv) use the
XP2 registration order. Nine trade products keep the raw Q8 amount.
The four international resource bonuses and the major partner bonus
apply to the city. Follower and path tile rates apply to the player.
Both transfers to and from other cities change the destination city's
trade component and return false. Only the outgoing gift reads Domestic.
The stock catalog has no dynamic rows for the two local luxury and
strategic resource bonuses, the partner bonus or either player rate.

Five unit products construct an empty const owner reference and leave it
empty. Spread charges retain the modifier owner, adjust the player's
Units counter on attachment and change only units with positive charges.
Removal reports the new count before requesting delayed death at zero.

The one-shot pressure grant retains the emergency owner. It snapshots
member religions before changing pressure, preserving duplicates even if
a subscriber changes the roster. They do not compare a running XP2 game.
