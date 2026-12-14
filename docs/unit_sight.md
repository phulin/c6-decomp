# Unit sight

The [manager](../include/GameCore/Unit/Sight/Manager.hpp) borrows the unit roster, [live tiles](plot_yield.md) and [visibility manager](visibility.md). Use the same map and players for all three. Each starting unit owns its ordered sight cache, see-hidden type and two bypass flags. Its existing `sight` field holds the current range. The unit's movement record supplies the current domain.

## Updating a unit

Set `StartingGrants::unit_sight` and `PlacementEffects::unit_sight` to use this manager during placement. Call `UpdateMap(unit, location, true)` to install or move sight. Positive range adds a fresh list before the old list is withdrawn. The first cached entry supplies the old origin even when the unit already occupies a new tile. Observers can inspect the old cache during both passes. Overlapping plots keep their visibility and can change hidden layers independently. Zero range only withdraws the previous list. Passing false removes the cached contribution, regardless of the supplied location.

`PolulateSight` is the native spelling. Use it to restore a missing list when the player's counts already include the unit. It leaves existing lists alone and never changes counts. Changes to range, hidden type and bypass flags re-evaluate a placed unit after writing the new value. Both passes read the **current** modifiers, including the hidden type. A change to hidden type can therefore leave previous hidden counts intact on the overlap.

`DoUpdateMap` sends a unit component (type 1), origin and current range to `ChangeVisibilityCount`. The center and first ring affect all hidden layers. Beyond them the configured hidden type applies for domain 0 on water and domain 2 on land. For each returned visible transition, the caller checks for a newly discovered feature on a previously unrevealed tile. A recon unit can receive the natural wonder award through the existing `GameCore::Unit::Experience::ChangeExperience`. Set `UnitType::promotion_class`, `reveal_wonder_xp`, the experience resolver and the non-attacking Q8 modifier (default 256). A qualifying award requires a resolver. The rules callback precedes the unit sight signal. Synchronous callbacks must preserve the active unit, map and list traversal.

## Visibility calculation

Each walk visits the center, then follows a clockwise axial spiral through one extra ring. Off-map steps still advance the spiral. Two direction-dependent neighbors can carry obstructions from the preceding ring. When both differ, their distances to the sight line choose which height carries forward. Exact ties use the lower obstruction and can mark the path as divided with the native 0x1000000 offset. The next step prefers an undivided path. The calculation uses doubled X coordinates for odd rows. On game-sized maps the line equation takes half-integer values, so the Q8 comparison with a tolerance of 0.05 distinguishes only exact ties.

The origin uses the terrain sight modifier, overridden to 1 by a defensible district. Supply the resolved defensibility flag on the live district and the two sight modifiers on terrain definitions. A feature can contribute a separate through modifier. Higher targets can appear above a lower obstruction. Otherwise the target must be within range and the origin at least as high as the obstruction.

`GetSightPlots` ignores both terrain and feature height on the extra ring. The early-return `IsInSightPlots` walk still includes terrain there and has no terrain bypass. `CanSeePlot` searches the unit's cache by plot index alone for its actual location when its range covers the request. Other requests use the single-target walk. An empty matching cache produces no match.

## Evidence and limits

The Linux research in `c6-re/config/linux/unit-archive-schema.json` identifies the unit's archived sight modifiers and plot list. The post-load check in `c6-re/tools/linux/load_archive_postlude_audit.py` records the cache repair call. The local inventory and disassembly of the pinned Linux XP2 build 15296837 supplied the traversal, constants, source component type, state changes and call order. The [records](functions/unit_sight.tsv) list 27 distinct addresses with [direct tests](../tests/GameCore/Unit/Sight/Manager.cpp). These use synthetic maps and live C++ managers. No original-engine comparison was run.

Use valid unit IDs, loaded definition indices, normal game ranges and in-bounds origins. An invalid origin yields an empty walk. As a simulator guard, buffer sizing rejects negative ranges before the unsigned loop. The module does not implement archive serialization, definition loading, player rules listeners or the calculation of the experience modifier. The tests check zero RNG consumption for ordinary movement and a below-threshold award. Other discovery effects and promotion choices can consume gameplay RNG.
