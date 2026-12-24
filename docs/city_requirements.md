# City requirements

A missing interface and
an interface with a null city have different meanings for population.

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
  occupy a defensible, noninternal district. A resolved MilitaryFormation of −1 accepts any
  formation on either path. Foreign and noncombat moves leave the cache alone.

## Districts

An active district must be completed and unmarked. MustBeFunctioning
defaults to true and additionally excludes pillaged districts.
`CityHasXSpecialtyDistricts` uses the existing city count with internal
districts excluded and specialty status required. Its subject lookup
permits a missing-interface fallback to the context.

XP2's Game::Signals debug fields identify construction at +0x528,
destruction at +0x570, pillage at +0x540 and repair at +0x558. The specific type condition
only subscribes to pillage and repair when functioning is required.
The specialty count subscribes to all four in either mode.

## Buildings

The building condition uses the owner's current replacement mapping.
A present, unpillaged replacement satisfies the requested base type.
Both construction and destruction recheck the subject city's component
ID even when the event concerns a different building type. Pillage changes
also recheck this condition.

The tier condition scans present buildings in definition order for a matching
government tier. A pillaged building still qualifies. Only construction and destruction
invalidate this condition.

## Purchased plots and nearby terrain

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

`CityHasNationalPark` requires strictly positive total park tourism. The handler compares the owning city of the base plot to
the subject city, including owner. The event player is ignored.

`CityIsOwnerCapitalContinent` first requires a city with an owner. It
succeeds if the owner has no capital. Otherwise it compares the center
tile to the player's stored home continent. The native getter at
`0x2b31280` delegates to `GetHomeContinent` at `0x212a220`. Capital changes
(+0x408) compare the new capital's owner to the player interface on the
subject.

XP2 allows replacements and compares
adjacency before percentage modifiers to the whole part of Amount.
Construction and destruction compare numeric city IDs across owners.
Pillage affects the next yield query but has no dedicated subscription.

These seven conditions use the pinned Linux XP2 disassembly and signal
field offsets.

## Wonders and improved resources

* The scan uses each raw building index and counts even
  pillaged wonders. Construction and destruction of any building in the
  same owner and city component refresh the result.
* A missing or unknown
  `ResourceType` resolves to −1 and still subscribes. Stock changes
  must match both owner and resource. City creation and destruction compare
  only the numeric city ID. Annexation and the four improvement signals
  inspect the current purchased plots, even when the event concerns another
  resource. Emit improvement changes with a pointer into the live yield map.
  The shared resource signals omit unused improvement payload fields.
