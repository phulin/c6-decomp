# Additional builder operations

[Function records](functions/builder_operations.tsv) cover four active Linux XP2
operations and their request, placement and definition functions. The
[direct tests](../tests/builder_operations.cpp) use synthetic initialized state.

## Binding the handlers

Use [Registry::RegisterAvailable](unit_operations.md) with the initialized
operation definitions, then bind the unit's context. Supply the same live unit,
queue, movement record, map and player state used by [Build Improvement](builder.md).

| Field in unit_operations::Worlds | Handlers and state |
|---|---|
| `build` | Remove Improvement and Build Improvement Adjacent share the builder's improvement definitions, owner lists, construction and destruction subscribers. |
| `planting` | Plant Forest uses the [terrain builder](terrain.md), [harvest](harvest.md) feature flags, add civic references and player-specific alternative civic unlocks. |
| `routes` | Build Route and the optional route placement for adjacent improvements share the [pillage](unit_pillage.md) route tiles and a ResourceClimate account. Bind this field for improvements allowing impassable movement. |

Load resolved route rows in collection order. Keep era indices aligned with
`Configuration::eras` and the active player's era. The caller supplies trade's
improved route level by tile owner, movement cost, builder and resource cost
rows, the builder player's resource account and route signal subscribers.
Missing XP2 extensions have zero charge cost, no tech and no unit-only flag.
The route type and cached era are signed bytes. Movement uses the supplied cost
and the route's bridge and pillage flags.

## Operation behavior

| Operation | Admission and effects |
|---|---|
| Plant Forest | Requires a moving civilian with charges, no Great Person assignment, no district, visible resource, improvement or feature, and an owned, unflooded tile. Terrain eligibility and the add civic still apply to visible-only queries. The operation sets the persistent added flag before the terrain write. It spends one charge and marks action, leaving the node removal flag untouched. |
| Remove Improvement | Requires movement, a charge, a removable improvement and no flood or fallout. The actor must own the tile, own the improvement or be the tile owner's suzerain. Execution reports the old type, removes it and finishes movement. Charges stay unchanged. |
| Build Route | Selects the best route at the unit's current plot. Full admission checks the supplied plot, builder relationship, charges and each cost against owned stock after reservations. Visible-only checks accept any resolved matching builder row. There is no movement test in the handler. Execution selects again, places the route, reports the start, debits affordable rows in order, records climate usage 2 and applies the charge cost. |
| Build Improvement Adjacent | Tests source fallout. With a resolved type, visible-only returns the adjacent flag. Missing type or coordinates require a result object to enumerate candidates. An explicit target checks prerequisites, adjacency to the actor, matching water state, unit type and placement. This path skips the adjacent flag. |

Removal and adjacent construction send the observer report before resolving
the old or requested improvement. This report can occur even if only the node
is removed. Both build operations use the local player's sight of the acting
unit for the visible action report. The adjacent operation reports worker
reallocation for the target city.

The route scan at `0x2bcdc40` selects the first highest placement value that
passes route presence, ownership, era, unit-only and technology checks.
A positive trade modifier starts a second scan for an exact placement value.
The last matching route that permits non-unit construction wins without
repeating the other checks. The route request field is read and retained
even though the XP2 handlers choose the route themselves.

Use a fresh `AdjacentPreview` for direct candidate queries. The radius-one
ring scan collects unique improvement IDs and plot indices independently.
Explicit target previews include positive yields from the definition's change
rows, appeal, housing, defense, fortification, air slots and missing
prerequisites. The [ordinary handler](builder.md) describes their shared
numeric behavior.

Execution faces the improvement toward the builder. An improvement allowing
impassable movement also places the best route at the target with player
argument -1, without separately billing its cost. The culture bomb uses the
actor's location. Fortification and worker reallocation use the target.
Adjacent construction always spends one charge. At zero charges an
unembarked combat unit keeps its moves. Build Route instead finishes moves
for a surviving combat unit, including an embarked one. Plant Forest requests
delayed destruction for every exhausted actor.

## Evidence and limits

The starting references were `c6-re/docs/linux-capture-readiness-effects.md`
for the Warrior's missing route-builder relationship and
`c6-re/docs/linux-unit-wire-operations.md` for the parameter kinds, at
`cd6565e7e76cabbff0ec59181887d14b00794e95`. Function boundaries, branches,
integer writes and event order came from local disassembly of Linux
`libGameCore_XP2.so` with SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.

These tests verify C++ state and selected RNG counters. There was no live
engine run or archived outcome comparison. The selected handlers have no
direct random calls. External effects such as visibility, culture bombs,
stockpile subscribers and worker inputs can change additional state or use
RNG. The remaining Plant Forest and Build Route handlers omit observer and
local visibility reports. Localized text and engine allocation details are
outside these checks.
[Unit operations](unit_operations.md) covers route and adjacent improvement streams. The manager passes no preview output. The direct
planting eligibility helper exposes a missing civic by ID. Invalid pointers,
malformed definition graphs and mismatched live worlds are outside the
supported inputs.
