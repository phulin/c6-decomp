# Terrain and feature placement

## Eligibility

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
  use a triangle or parallelogram. A zero result continues to the
  built-in shape. The pair, triangle and parallelogram paths scan adjacent
  lakes after appending the plots but preserve their success flag.

## Map changes

The report carries
the requested value. The live founding and yield plots receive the resolved
terrain. The builder changes the land count, clears river and cliff edges
on land to water changes, and clears cliffs on water to land changes.
Removal visits directions 3, 2, 1, 0, 5, 4 before recalculating crossings
on the original terrain. A direction-zero river removal sends the neighbor's
X twice. The active
World Builder manager bypasses edge cleanup and [resource validation](resource_reveal.md).
This flag is independent of the map configuration used by placement.

A single-tile setter
does no legality check. A multi-tile setter first resolves the shape while
ignoring existing features. It removes old features across the entire list
before allocating a layout and assigning new members. A lake sets terrain 15. Only the
first member affects the map and area natural wonder counts. Harvest removal uses
the same layout store and feature setter.

The combined terrain and continent setter registers the new continent
only when the terrain changes. The report and appeal update follow both
writes. A single-plot placement query returns the origin without checking
legality. A multi-plot query checks the shape and expects a definition
index. Existing feature lists come from the shared layout in stored order.

## Rivers, cliffs and sea level

The three river setters store the east, southeast and southwest edge flags
and signed flow bytes on one plot. A flag change recomputes crossings there
and on all six neighbors, changes the area count, reports the change, then
writes the flow. A flow-only change skips those updates. Cliff setters
refresh only the two plots that share the edge. The general cliff setter
checks the opposite neighbor even for a locally stored edge. Event delivery
for both setters observes the visibility message gate.

An addition
with an ID registers the river and its edge after changing the plot. Direct builder
calls affect the plot without registering a river.

The terrain manager accesses the same lowland model and handler stored by
[climate](climate.md). Sea-level events forward the lowland and event types
to that handler. The event argument is used for presentation in XP2.

## Map generation

`GetInlandCorner` shuffles the origin, northeast, northwest and west before
testing any candidate. The southeast corner touches the
plot itself, its east neighbor and its southeast neighbor.

`SetContinentType` updates founding and yield views, registers each new
continent and extends its raw coordinate bounds. Non-lake water clears the
continent. Reassignment leaves old bounds intact. `StampContinents` takes
the map definition count and ordered continent indices. The map RNG shuffles the indices even if
the area count check later prevents stamping. The fallback size ranking
uses descending order.

## Building territories

The builder creates lakes in slot order, then visits larger bodies of
water in descending size order. Missing landmass references on land are treated as
nonmatches.

The splitter first labels narrow seas using distance from the shoreline.
It expands competing labels in queue order with horizontal wrapping only.
The ocean search also uses impassable plots as obstacles. It restores the
water mask before expanding from connected groups of terminal nodes at
distance four or greater. Short dead ends can merge adjacent groups.
When the first ocean search has no terminal nodes, XP2 creates a sea for
mark zero even if that yields an empty record. If there are terminal nodes
but none reaches distance four, the splitter can leave plots unassigned
for the subsequent terrain-class search.

The land search groups adjacent plots of the same terrain class. Each
seed gets its territory ID before the search closes it. The duplicate
guard leaves the seed out of the counts and centroid, including for
one-plot territories. The scan overwrites the search bounds at the seed,
then expands at most one edge per subsequent visit. Multi-plot natural
wonders count as one feature at the lowest plot index.

XP2 uses
one-based descending ranks in `GetSizeNthSmallest` and retains only water
when the flag is set. Nonpositive ranks return -1 here.

## Territory discovery

Use resolved terrain classes and the current map size's XP2
label thresholds. Water territories test lake before sea and otherwise
use ocean rules. Each class has its own list of used names, cleared by
terrain manager reset. Lowland records survive this reset.

Matching civilization links retain duplicates and their original order.
An empty preferred list falls back to unused definitions, excluding names
associated with other majors that were ever alive. A nonempty list uses one gameplay draw, even for a single option.
An ordinary volcano records its discoverer even if no name is available.
A later discovery can retry an unnamed river or territory.

## Evidence

The harvest dependency notes under `c6-re/evidence/linux/builder-chop-*`
cover the existing removal and impassability path. The placement checks
come from the inventory and disassembly of the Linux XP2 library with
SHA-256 `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
The lowland ownership evidence also includes
`c6-re/docs/native-arena-minimal-map-projection.md` and the field descriptions
in `c6-re/docs/linux-map-state.md`.
