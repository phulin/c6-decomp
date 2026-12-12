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

## Evidence

The harvest dependency notes under `c6-re/evidence/linux/builder-chop-*`
cover the existing removal and impassability path. The placement checks
come from the inventory and disassembly of the Linux XP2 library with
SHA-256 `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
Tests use synthetic maps and definitions. No original-engine comparison
was run for these cases.
