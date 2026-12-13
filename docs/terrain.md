# Terrain and feature placement

Use a `terrain::Builder` with a [harvest world](harvest.md) and
[wonder rules](wonders.md) sharing one builder, initialized map and player
visibility manager. Populate `features` in yield definition order. Supply
the landmass IDs, sizes, terrain and water fields of the founding plots,
the river flags of the yield plots and the directional crossing masks.

## Eligibility

The [placement checks](../tests/terrain.cpp) cover the Linux XP2 behavior in
the [function records](functions/terrain.tsv). An index of -1 always passes.
Ignoring an existing feature leaves the city gate in place. A World Builder
map skips the coast, river, lake, distance and adjacency rules unless the
definition opts in. Shape, excluded nearby features and valid terrains
still apply. A lake feature can occupy an existing lake even where the
terrain would otherwise fail.

* River requirements use the plot flag or a crossing toward an existing
  neighbor. A river exclusion uses the plot flag or an adjacent river plot.
* Distance scans include the center except for feature avoidance. The
  minimum land rule rejects closer land for minima of two or more. The
  wonder exclusion rejects equality too. Feature avoidance floors the
  map plot count times a Q8 multiplier, then caps that radius. The defaults
  come from the pinned Linux Base gameplay data in `globalparameters.xml`.
* Multi-tile placement checks the origin again with recursion disabled.
  Failed directions leave the origin alone in the result. Unspecified
  direction tries 0 through 5 in order. The two special placement names
  select a straight line or L shape. Other three- and four-tile features
  use a triangle or parallelogram. Supply the World Builder custom placement
  query for named layouts on those maps. A zero result continues to the
  built-in shape. The pair, triangle and parallelogram paths scan adjacent
  lakes after appending the plots but preserve their success flag.

## Map changes

Use `SetTerrainType` for a terrain index or hash. It resolves a missing
definition through the fallback hash, then the first row. The report carries
the requested value. The live founding and yield plots receive the resolved
terrain. The builder changes the land count, clears river and cliff edges
on land to water changes, and clears cliffs on water to land changes.
Removal visits directions 3, 2, 1, 0, 5, 4 before recalculating crossings
on the original terrain. A direction-zero river removal sends the neighbor's
X twice. Supply river counts, masks and area totals consistently. The active
World Builder manager bypasses edge cleanup and [resource validation](resource_reveal.md).
This flag is independent of the map configuration used by placement.

Use `SetFeatureType` to add, replace or clear a feature. A single-tile setter
does no legality check. A multi-tile setter first resolves the shape while
ignoring existing features. It removes old features across the entire list
before allocating a layout and assigning new members. Supply valid plot
indices for the explicit list overload. A lake sets terrain 15. Only the
first member affects the map and area natural wonder counts. For a fresh
layout cache the simulator uses the first free nonzero 16-bit slot. Supply
`allocate_layout` when recycled slot order matters. Harvest removal uses
the same layout store and feature setter.

Bind the map's [volcano lists](map_turn.md) for volcanic definitions. Ordinary
volcanoes require a `store_volcano_data` binding for affected plots and
event frequencies. The plot lookup stores the list kind and index. Removal
does not unregister volcanoes in the observed change handlers. Reports,
appeal and cleanup when a plot becomes impassable use the harvest world
hooks. [Appeal](appeal.md) can bind these updates to live map and city records.
The caller maintains landmass membership, area sizes and independent
builder snapshots such as mountain and coastal land flags. The tests check
that terrain and feature changes make no direct gameplay or map RNG draws.
Subscribers can consume RNG.

## Rivers, cliffs and sea level

The three river setters store the east, southeast and southwest edge flags
and signed flow bytes on one plot. A flag change recomputes crossings there
and on all six neighbors, changes the area count, reports the change, then
writes the flow. A flow-only change skips those updates. Cliff setters
refresh only the two plots that share the edge. The general cliff setter
checks the opposite neighbor even for a locally stored edge. Event delivery
for both setters observes the visibility message gate.

Use `RiverEdits` with the [river manager](rivers.md) bound to the same map
for script operations. The host supplies converted arguments. An addition
with an ID registers the river and its edge after changing the plot. Removal
looks up the actual ID even if a different ID was supplied. Direct builder
calls affect the plot without registering a river.

The terrain manager accesses the same lowland model and handler stored by
[climate](climate.md). Sea-level events forward the lowland and event types
to that handler. The event argument is used for presentation in XP2.

## Map generation

`GetInlandCorner` shuffles the origin, northeast, northwest and west before
testing any candidate. It consumes four map draws, including one with bound
one, even when there is no inland corner. The southeast corner touches the
plot itself, its east neighbor and its southeast neighbor.

Supply shallow terrain IDs, water and landmass state for `GetClosestWater`.
Searches begin at radius one and stop at half the larger map dimension,
rounded up, or an earlier positive cap. Bits 1 and 2 enable sea and lake,
and 4 and 8 select shallow and deep water. The first sea wins a tie.
Bit 16 defers lakes to the end of the search. Bit 32 skips returning a sea
and reads the lake slot when saving a fallback, even for a sea-only ring.

`SetContinentType` updates founding and yield views, registers each new
continent and extends its raw coordinate bounds. Non-lake water clears the
continent. Reassignment leaves old bounds intact. `StampContinents` takes
the map definition count and ordered continent indices. Populate the land
plot count and area sizes first. The map RNG shuffles the indices even if
the area count check later prevents stamping. The fallback size ranking
uses descending order. Bind region recalculation and continent building
through `recalculate_regions` and `build_continents`.

## Evidence

The harvest dependency notes under `c6-re/evidence/linux/builder-chop-*`
cover the existing removal and impassability path. The placement checks
come from the inventory and disassembly of the Linux XP2 library with
SHA-256 `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
The lowland ownership evidence also includes
`c6-re/docs/native-arena-minimal-map-projection.md` and the field descriptions
in `c6-re/docs/linux-map-state.md`. Tests use synthetic maps and definitions. No original-engine comparison
was run for these cases.
