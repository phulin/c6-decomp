# Additional builder operations

[Function records](functions/builder_operations.tsv) cover four active Linux XP2
operations and their request, placement and definition functions.

## Handlers

Missing XP2 extensions have zero charge cost, no tech and no unit-only flag.
The route type and cached era are signed bytes.

## Operation behavior

| Operation | Admission and effects |
|---|---|
| Plant Forest | Requires a moving civilian with charges, no Great Person assignment, no district, visible resource, improvement or feature, and an owned, unflooded tile. Terrain eligibility and the add civic still apply to visible-only queries. The operation sets the persistent added flag before the terrain write. It spends one charge and marks action, leaving the node removal flag untouched. |
| Remove Improvement | Requires movement, a charge, a removable improvement and no flood or fallout. The actor must own the tile, own the improvement or be the tile owner's suzerain. Execution reports the old type, removes it and finishes movement. Charges stay unchanged. |
| Build Route | Selects the best route at the unit's current plot. Visible-only checks accept any resolved matching builder row. There is no movement test in the handler. Execution selects again, places the route, reports the start, debits affordable rows in order, records climate usage 2 and applies the charge cost. |
| Build Improvement Adjacent | Tests source fallout. With a resolved type, visible-only returns the adjacent flag. Missing type or coordinates require a result object to enumerate candidates. An explicit target checks prerequisites, adjacency to the actor, matching water state, unit type and placement. This path skips the adjacent flag. |

All four handlers send a coordinate report first for the owner or observer
1000, even when the route search fails. Planting samples local plot visibility
before the start event. Route construction checks local unit visibility after
that event, as does adjacent construction. The adjacent operation reports worker reallocation for the
target city.

The route scan at `0x2bcdc40` selects the first highest placement value that
passes route presence, ownership, era, unit-only and technology checks.
A positive trade modifier starts a second scan for an exact placement value.
The last matching route that permits non-unit construction wins without
repeating the other checks. The route request field is read and retained
even though the XP2 handlers choose the route themselves.

A route replacement clears pillage and reports removal before writing the
type. Valid additions recalculate connectivity and update the route layer for
living players with current sight and for player 1000. The local observer
receives the reveal state if the remembered route matches. Removal leaves the
remembered type alone. Disabling messages preserves cache writes and the
gameplay signal. World Builder suppresses the latter. [Routes](routes.md)
computes the high and low connection bits from neighboring routes.

The radius-one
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
unembarked combat unit keeps its moves. Plant Forest requests
delayed destruction for every exhausted actor.

## Evidence

The starting references were `c6-re/docs/linux-capture-readiness-effects.md`
for the Warrior's missing route-builder relationship and
`c6-re/docs/linux-unit-wire-operations.md` for the parameter kinds, at
`cd6565e7e76cabbff0ec59181887d14b00794e95`. Function boundaries, branches,
integer writes and event order came from local disassembly of Linux
`libGameCore_XP2.so` with SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
