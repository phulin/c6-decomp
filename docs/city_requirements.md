# City requirements

[Declarations](../include/GameEffects/Requirements/City.hpp) · [Implementation](../src/GameEffects/Requirements/City.cpp) · [Function records](functions/city_requirements.tsv)

Resolve the subject through `CityQueries::city`. A missing interface and
an interface with a null city have different meanings for population.
The views borrow the same population and cultural identity that city
activation updates. Pass the signal bus to each leaf and keep the supplied
unit, city and district views alive while they are referenced.

* **Population** uses the integer part of the Q8 Amount, defaulting to zero.
  Only a missing subject interface permits fallback to the context. A
  population event compares numeric city IDs on the subject, regardless of
  owner, and reads the new population instead of using the event delta.
* **Full loyalty** compares raw loyalty against the configured maximum in Q8.
  Missing parameters fail. Only a matching city component, including owner,
  invalidates the cached result.
* **Garrison** checks defensible districts in city order. The regular lookup
  requires both the presence flag and a unit. For a friendly unit able to
  attack, movement to the city center saves the moving unit for the next
  check. A different destination clears it. While saved, the unit must
  occupy a defensible, noninternal district. The regular garrison flag has
  no effect on this path. A resolved MilitaryFormation of −1 accepts any
  formation on either path. Foreign and noncombat moves leave the cache alone.

The [Granary fixture](../tests/GameCore/City/Turn.cpp) connects population and
loyalty signals during two turns. Religion observes the new citizen before
the population requirement updates. The second turn's loyalty loss clears
the full-loyalty condition. [Isolated tests](../tests/GameEffects/Requirements/City.cpp)
exercise both garrison paths, mismatched events, missing interfaces and
thresholds. All three use supplied Linux XP2 disassembly and synthetic
state. No original-engine comparison was run.

## Districts

Bind the city's existing `GameCore::City::Districts` as `CityView::zoning`. Supply
`DistrictRules::replaces` with base district indices in each unique district's
definition order. A generic match takes only the first base on each side,
so two replacements of the same base can match. ExactMatch defaults to
false. A missing exact match becomes `NeverMet` when the player's build
mapping rules out that type. Bind each pending deletion to its live
`CaptureDistrict`. Unbound entries count as unmarked.

An active district must be completed and unmarked. MustBeFunctioning
defaults to true and additionally excludes pillaged districts.
`CityHasXSpecialtyDistricts` uses the existing city count with internal
districts excluded and specialty status required. Its subject lookup
permits a missing-interface fallback to the context.

XP2's Game::Signals debug fields identify construction at +0x528,
destruction at +0x570, pillage at +0x540 and repair at +0x558. Forward
the owning city's component ID at each event. The specific type condition
only subscribes to pillage and repair when functioning is required.
The specialty count subscribes to all four in either mode.

## Buildings

The building condition uses the owner's current replacement mapping.
A present, unpillaged replacement satisfies the requested base type.
Both construction and destruction recheck the subject city's component
ID even when the event concerns a different building type. Pillage changes
also recheck this condition.

The tier condition scans present buildings in definition order for a matching
government tier. Pass a missing tier for an absent definition or null tier
string. A pillaged building still qualifies. Only construction and destruction
invalidate this condition. The signal fields at +0x1f8, +0x210 and +0x228
were identified in the supplied Game::Signals debug information.

## Purchased plots and nearby terrain

Bind `CityQueries::world` to the transfer manager and `plots` to the
corresponding yield map. The manager's city records supply purchased plot
indices and the map supplies current tile attributes. The host keeps these
views consistent and forwards game events.

* `CityHasFeature` searches every purchased plot, including distant ones.
  A type of −1 matches a plot with no feature. Placement and removal
  (+0x630, +0x648) anywhere recheck a matching type. Annexation (+0x10f8)
  checks the plot index against the city's current purchases. Construction
  and destruction (+0x288, +0x2e8) compare numeric city IDs across owners.
* `CityHasXFeatureType` and `CityHasXTerrainType` visit the center and three
  rings. Any matching tile belonging to the city's owner counts, including
  a neighboring city's tile. Both compare against Amount shifted right
  eight bits. The feature count begins at zero. XP2 sets the terrain
  count to one before visiting the center at `0x23b33a2`. With Hills
  enabled, the jump table at `0x2e5cff8` also counts 1, 4, 7, 10 and 13
  for requested terrain indices 0, 3, 6, 9 and 12 respectively.
* The two counts subscribe only to conquest (+0x2d0) and annexation
  (+0x10f8). They require a nonnull event city and compare the event
  player to the subject city's owner. A feature change alone leaves
  the cached count condition unchanged.

## Parks, capital, adjacency and power

`CityHasNationalPark` requires strictly positive total park tourism.
Bind `parks` to the national parks manager and forward its construction
event (+0x888). The handler compares the owning city of the base plot to
the subject city, including owner. The event player is ignored.

`CityIsOwnerCapitalContinent` first requires a city with an owner. It
succeeds if the owner has no capital. Otherwise it compares the center
tile to the player's stored home continent. The native getter at
`0x2b31280` delegates to `GetHomeContinent` at `0x212a220`. Capital changes
(+0x408) compare the new capital's owner to the player interface on the
subject. Bind this lookup independently through `CityQueries::player`.

For `CityHasHighAdjacencyDistrict`, supply `DistrictRules::yields` for the
districts in the zoning roster. XP2 allows replacements and compares
adjacency before percentage modifiers to the whole part of Amount.
Construction and destruction compare numeric city IDs across owners.
Pillage affects the next yield query but has no dedicated subscription.
Both this test and the capital test permit a missing city interface to
fall back to the context. Their event handlers only look at the subject.

`CityIsPowered` reads the bound `PowerCity` and calls `IsFullyPowered`.
Forward `PowerRules::signal` (+0x450) with the affected city. The callback
passes false to the handler, which rechecks the live state on a matching
owner and city ID regardless of the flag.

These seven conditions use the pinned Linux XP2 disassembly and signal
field offsets. The [tests](../tests/GameEffects/Requirements/City.cpp) exercise
synthetic state, including live park designation and power changes.
The caller resolves definition indices and arguments and supplies the
signal connections. There was no original-engine comparison.

## Wonders and improved resources

Bind both leaves before initialization and keep the query objects alive.
The subject alone supplies the city. Neither check falls back to the context.

* `CityHasAnyWonder::Bind` takes city queries and building definitions in
  collection order. The scan uses each raw building index and counts even
  pillaged wonders. Construction and destruction of any building in the
  same owner and city component refresh the result.
* `CityHasResourceTypeImproved::Bind` takes city queries with the transfer
  world and resource queries with the yield map. A missing or unknown
  `ResourceType` resolves to −1 and still subscribes. The test counts visible
  resources on working plots with an unpillaged improvement. Stock changes
  must match both owner and resource. City creation and destruction compare
  only the numeric city ID. Annexation and the four improvement signals
  inspect the current purchased plots, even when the event concerns another
  resource. Emit improvement changes with a pointer into the live yield map.
  The shared resource signals omit unused improvement payload fields.

[Direct tests](../tests/GameEffects/Requirements/City.cpp) use synthetic state and the
pinned Linux XP2 listings. Event delivery and definition names are supplied.
There is no new original-engine comparison.
