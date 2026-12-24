# Roads and portals

[Builder records](functions/builder_operations.tsv) cover road placement and search.
[Route records](functions/routes.tsv) cover the bit fields, portals, sparse table
and stream methods.

## Road state

A successful new search adds the path to
the graph before road placement. `PlaceRoadAlongPath` lives on the builder
because the native trade method accesses the map's route builder and uses
no additional trade state. Each eligible path tile issues a connectivity
update even when its type is unchanged. A same-type write leaves a pillaged
road damaged. A new type clears damage. `UpgradePlayerRoutes` scans owned
roads in plot order and restores damage after the replacement signal.

The unrestricted maximum uses the first strictly greatest placement above
-1.
Non-city plots must have exactly the requested route type. Pillage and
ownership do not block them. A foreign city allows traversal and only a
matching owner contributes to the returned pair.

The six neighbor types are sampled before reporting. Each ordered pair of
distinct road directions occupies two bits. An isolated neighbor uses its
one-based direction in bits 60–62. The mask selects neighbors for one more
calculation with a zero mask. Neighbor and trade path reports go to
`connection_update`, while `connection_report` receives the center update
from the existing builder refresh.

## Portal state

XP2 compares fixed-vector allocator addresses at
0x2bd1a60, then moves individual area pointers at 0x2bd1900 for distinct
objects. The source retains all three lists.

Adding a source checks all other entrances in vector order. Nonadjacent
entrances sharing a mountain area gain reciprocal exits. Removing a source
rebuilds the remaining areas and prunes exits *to* that entrance from
portals with no remaining area in common. A retained entrance can therefore
have a one-way exit. The manager must outlive the callback, and the returned coordinate
view lasts until the next query.

Table initialization resets the plot slots but
leaves the dense vector alone. The component writes version 1 followed by
the version 1 table header, dimensions and count. Nonempty tables write one
shared version 2 followed by each entrance, counted exits and counted
sources. Loading preserves exit order and attaches areas from the source
plots. Historical version 1 records recover sources from the radius-one
neighborhood using the resolved improvement hash `0xb94f099c`. Streams assume valid dimensions, plot
indices and representable counts. Invalid entrance writes and truncated
streams raise local exceptions.

## Evidence

The initial references at c6-re commit
`cd6565e7e76cabbff0ec59181887d14b00794e95` were
`docs/linux-yield-monitor-headless-scope.md`, `docs/linux-map-state.md`,
`docs/linux-map-codec-review.md` and `docs/linux-movement-cost-native-review.md`.
Control flow and field order came from the pinned Linux XP2 disassembly,
SHA-256 `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.

The archived map described there has no portals.
