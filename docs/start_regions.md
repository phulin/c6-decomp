# Linux XP2 starting positions

[Function records](functions/start_regions.tsv) cover explicit start wrappers,
land regions and ocean starts. The existing [initializer](initialization.md)
owns the ordered explicit position tree, player configuration and plot flags.
The script host can use `StartPositions` with a player ID, a leader or a
civilization. The two definition lookups accept dense indices first. An
out-of-range value through 0x7ff cannot name a hash. The initializer counts
matching entries, draws once from gameplay RNG only for multiple matches,
then looks up the selected index in plot order.

## Using the map

Create one `GameCore::Map::StartPositioner` per map from its
`GameCore::Map::Terrain::Builder` during setup. Construction, `Uninitialize` and
`Initialize` clear the shared explicit tree without clearing individual
plot flags or reporting configuration changes. The same map, terrain
builder, yield rules, grants and initializer must remain alive. Cached
fertility constants are local to this simulation.

1. Stamp continents on the terrain builder. Supply landmass IDs on the
   founding plots, active landmass rows in native container order, mountain
   and coast flags and deposit counts on builder tiles. Bind `fresh_water`
   and supply `parameters`, `major_distance` and `exclusion_zone`. Natural
   yields use the live rules. Strategic bonuses use the technology and
   civic definition graphs on the grants manager and the configured era.
2. Call `DivideMapIntoMajorRegions` with the requested count, both
   fertility minima and the largest-landmass flag. It initializes the
   caches. A standalone fertility query also requires initialization.
   The host chooses plots, marks used regions and writes explicit starts.
3. Call `DivideMapIntoMinorRegions` after placing majors. Each existing
   major is copied into the minor list with its used and division fields
   reset. The rescore reads explicit starts in plot order. It halves the
   exclusion radius again for each start when no region was supplied.
4. Ocean placement takes a list of existing land starts. Its return value
   counts newly placed ocean starts. Successful calls append their results.
   It does not register player positions. The script can read them with
   `GetOceanStartTile`.

## Evidence and limits

The supplied Linux research on resident start selection identifies the
initial tree-size check. Its unsuccessful setup does not provide a region
or ocean placement trace. The implementation follows the pinned XP2
disassembly, including the following branches.

* The per-plot continent copy at 0x2d0d1d0 receives temporary count and
  fertility increments. Each copy is discarded after the persistent
  area update. The area update at 0x2d0e6d0 can
  expand just one edge per visit.
* The split table at 0x2f83c94 covers counts 2 through 24. A count of 19
  produces two groups of ten planned divisions. Each group yields twelve
  regions. Counts above 24 emit nothing. The first child keeps the parent
  plot count and prior cuts. The other children start with fresh flags.
  Row scans always use unpenalized scores, even during minor subdivision.
  Remainders wrap in 32 bits if a row overshoots a penalized total.
* The edge test at 0x2d0edd0 uses Y on all four edges. Supply a valid
  major region or −1. XP2 permits a one-past index through its size check
  before an unchecked access. The standalone implementation uses checked
  access there and for region and ocean slot lookups.
* The ocean radius at 0x3c00574 is three. The reduced count uses two
  and the reduced placement uses one. Candidate runs continue across
  row ends. Relaxed passes append duplicate candidates and ranking
  retains previously selected plots. No region or ocean function draws RNG.
  The entries at 0x2d10b40 through 0x2d10c40 implement range movement
  during vector insertion. Direct tests cover the typed helpers, including
  empty ranges and overlapping shifts. Placement uses standard vector storage.

The tests use synthetic maps and definitions. They exercise every
subdivision count through 25, plot and region traversal order, tied ocean
ranking, unsuccessful placement and both RNG streams. Sorting follows
the native 28-element partition threshold and preserves equal keys within
the final pass. Tie order in the exceptional depth-limit heap fallback is
unverified. Lua argument conversion and script choices remain external.
No live or archived native output comparison was performed for these methods.
