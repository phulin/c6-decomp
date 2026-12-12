# District placement

The Linux XP2 inventory links the queue's front check at `0x2857170` to
`Map::Improvement::Builder::CanHaveDistrict` at `0x2a3b780` through the
call at `0x2857547`. The control flow here comes from disassembly of the
pinned Linux XP2 library (SHA-256 `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`).
The supplied `c6-re/docs/linux-city-district-state.md` and
`c6-re/evidence/linux/city-district-state.json` describe the city slot,
plot owner and district identity conventions. The [function records](functions/district_placement.tsv)
list each new address and its direct test. The three extended queue
checks remain partial in [cities.tsv](functions/cities.tsv).

## Binding

Create one `district_placement::World` over the [wonder](wonders.md) and
[improvement](builder.md) map bindings and the district definition span.
Keep one `PlayerDistrictProduction` per owner. For every city, keep a
`district_placement::Construction` referencing the world and city, then call
`Bind` with that city's `DistrictProduction`. These bindings and the shared
catalog must stay alive while the queue uses them. Binding initializes the
modifier vectors, connects population and hazard queries, and installs a
district cost count if the player has none. Supply definition indices in
the same order in the production and plot catalogs. A complete roster of
bound cities supplies the player's district instances.

Use `World::CanHaveDistrict(plot, district, player, city_id)` for a potential
site. It resolves the city by the low 16 bits of the requested ID, obtains
the queue feature override and checks removal and harvesting in potential
mode. The builder overload compares the plot's owning city ID against the
full ID. An unclaimed plot can pass the potential check. Normal production
also requires the player's ownership. Both modes enforce the three-hex
radius when given a city. The public queue call with no plot scans the
city hexspace, skipping the center, and checks potential alternatives on
owned rejected plots. Only ordinary accepted sites make that search succeed.

## Branches with different effects

* A city center, national park or flooded site fails before repair. A
  completed district can only pass the map query as a matching pillaged
  instance belonging to this city. An unfinished match goes through the
  remaining tests, skipping the player limit, visible resource gate and
  one-per-city rejection. Public queue admission separately checks
  contamination. Queued repair uses the different results overload.
* For a fresh site, any nonnegative player limit activates a check for
  **any** existing instance of this type, including unfinished and pillaged
  ones. The queue compares its count to the numeric limit. City limits
  include replacements. Population counts exclude internal districts and
  include unfinished and pillaged districts requiring population.
* A player's positive required-feature counts supersede the district list
  for a land specialty. The district list takes precedence over the queue
  override, XP2 feature permission and removal. The native adjacency
  query named `CanBeBuiltAdjacentToCity` returns true when a prohibition
  applies. The builder then rejects a neighboring city of any owner.
* An aqueduct requires the owning center in the first ring. A lake,
  mountain, feature with hash `0x621f53a3` or crossing must be on another
  edge. Canals reject adjacent canals and count three or four transitions
  between connections and other neighbors in direction order, without
  comparing direction five back to zero. Optional XP2 row order controls
  which canal definition resolves first.
* A one-per-river site needs two incident edges of its floodplain river.
  An intact completed instance anywhere on that river blocks placement.
  A second query checks all instances owned by the city owner and allows
  the current matching site. A non-floodable river record itself returns
  true from the district query without setting the output owner.

## State changes and limits

`PreCreateDistrict` writes the zoning plot and makes three independent map
queries before placement. They determine whether to clear a feature or
resource. The map setter can proceed even if the first answer is false,
which matters for internal grants. The local map owns stable district work
and state objects. The city production list, plot and city yield view share
the new state. The setter clears the old improvement before calling the
creation yield hook with the old improvement ID. A matching type returns
success immediately. Removal drops the corresponding live references.

Supply initialized player permissions, rule rows, visibility, terrain and
river topology, directional river crossings, and occupancy and city AI
decisions. The local registry uses district pointers and omits recycled
district IDs, allocation events, transfer bookkeeping, and the full
creation and destruction subscribers. Terrain change subscribers, the
grant calculation behind the yield hook and diagnostic output maps remain
external. Rebind after ownership changes.

[Direct checks](../tests/district_placement.cpp) exercise these branches,
including rejected orders, both kinds of district counts across cities,
shared placement, cost locking, completion, overflow and unchanged
gameplay and map RNG counters. These are synthetic checks. The Campus
cost and progress values parallel the existing recorded example in
[production](production.md). No new native comparison was run.
