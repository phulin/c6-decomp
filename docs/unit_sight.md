# Unit sight

Each starting unit owns its ordered sight cache, see-hidden type and two bypass flags. Its existing `sight` field holds the current range.

## Updating a unit

Positive range adds a fresh list before the old list is withdrawn. Observers can inspect the old cache during both passes. Overlapping plots keep their visibility and can change hidden layers independently. Zero range only withdraws the previous list.

`PolulateSight` is the native spelling. Changes to range, hidden type and bypass flags re-evaluate a placed unit after writing the new value. Both passes read the **current** modifiers, including the hidden type. A change to hidden type can therefore leave previous hidden counts intact on the overlap.

`DoUpdateMap` sends a unit component (type 1), origin and current range to `ChangeVisibilityCount`. The center and first ring affect all hidden layers. Beyond them the configured hidden type applies for domain 0 on water and domain 2 on land. A recon unit can receive the natural wonder award through the existing `GameCore::Unit::Experience::ChangeExperience`. A qualifying award requires a resolver. The rules callback precedes the unit sight signal. Synchronous callbacks must preserve the active unit, map and list traversal.

## Visibility calculation

Each walk visits the center, then follows a clockwise axial spiral through one extra ring. Off-map steps still advance the spiral. Two direction-dependent neighbors can carry obstructions from the preceding ring. When both differ, their distances to the sight line choose which height carries forward. Exact ties use the lower obstruction and can mark the path as divided with the native 0x1000000 offset. The next step prefers an undivided path. The calculation uses doubled X coordinates for odd rows. On game-sized maps the line equation takes half-integer values, so the Q8 comparison with a tolerance of 0.05 distinguishes only exact ties.

The origin uses the terrain sight modifier, overridden to 1 by a defensible district. A feature can contribute a separate through modifier. Higher targets can appear above a lower obstruction. Otherwise the target must be within range and the origin at least as high as the obstruction.

`GetSightPlots` ignores both terrain and feature height on the extra ring. The early-return `IsInSightPlots` walk still includes terrain there and has no terrain bypass. `CanSeePlot` searches the unit's cache by plot index alone for its actual location when its range covers the request. Other requests use the single-target walk. An empty matching cache produces no match.

## Evidence

The Linux research in `c6-re/config/linux/unit-archive-schema.json` identifies the unit's archived sight modifiers and plot list. The post-load check in `c6-re/tools/linux/load_archive_postlude_audit.py` records the cache repair call.

An invalid origin yields an empty walk. Other discovery effects and promotion choices can consume gameplay RNG.
