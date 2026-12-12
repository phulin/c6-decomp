# Diplomatic relations at the world turn boundary

The [function records](functions/relations.tsv) cover the gameplay paths in
the pinned Linux XP2 library. The Linux research workspace provided no
matching turn trace. The local inventory identifies the virtual call from
`0x2d7801b` to `0x29826a0` and direct edges to the points, expiry, research
and grievance routines. Branches, arithmetic and event order come from
disassembly at those addresses. The tests use synthetic state. There is no
live or archived engine comparison for these results.

## Bindings

Use one `diplomacy::DiplomaticRelations` per game and bind
`players[id]` to the same [PlayerDiplomacy](diplomacy.md) used for upkeep.
Pass ordered living major IDs to `DoTurn` and keep `ever_alive_majors`
current, including eliminated players. Supply valid slots for both lists.
The component extends [movement](movement.md)'s reverse triangular
`Relations` table. Use `index(a,b)` for the pair slot. The base table
supplies war types, alliance types and permanent flags. Other pair fields
include declaration turns, defensive pacts, grievances and tension.

Use `SetHasMet` to update both player views. Initial contacts must be
symmetric since the lower ID's flag supplies the global query. Use
`PlayerDiplomacy::SetHasAllied` for an ordinary alliance transition.
It updates both alliance flags and handles open border counts. When
loading existing state, synchronize player war and alliance flags with
the global table. Movement placement and other consumers that own copies
need refreshed views after changes.

Supply global parameter values, game speed, active era grievance decay
rate, and player modifiers. A missing XP2 era row contributes zero.
Optional sources bind the trade graph, governor assignments and modifiers
by recycled ID, owned cities, city transfer occupation cache and player
research. Supply the initializer's player roster for city order when
displacing spies. Without a roster the city map must already be in order.
A missing optional source contributes no effect. A research award requires
both technology stores and the game graph. Supply the resolved research
alliance index and critical technology indices from the definitions.

## Order and edge cases

1. At `0x2982730` only living allied pairs with the lower ID first accrue
   points. Each direction with any active trade routes earns its bonus once.
   At most one common enemy bonus applies. Governor points must be positive.
   Both players receive the same increment. A level change for the first
   player dispatches the level signal, then notification `0x26f5feec` to the
   second and first players in that order.
2. At `0x2982a40` the friendship cutoff must be positive before checking
   **either** expiry or research. Both limits use scaling key `0xafc894aa`.
   Roster order determines which player handles the expiry. The declaration
   stamp must be strictly earlier than its cutoff. An ordinary alliance can
   expire while a permanent alliance preserves the friendship. A standalone
   friendship expiry sends `0x8090125a` and an alliance expiry sends
   `0xff0932c7`. In both cases the second player receives the first notice.
   The alliance event at `0x29840d8` converts the stored type to a boolean
   by comparing against zero. This reports false for index 0 and true for
   removal at -1.
3. Within that same pass, the lookup at `0x2982ed5` uses alliance hash
   `0xd22c5d65` after expiry. The lower player ID supplies the research
   interval. A positive whole number of elapsed periods triggers a search
   in each direction, starting with the lower ID. The last eligible critical
   technology in graph order wins, with the last ordinary candidate as
   fallback. The partner can have acquired or just boosted it. Each choice
   immediately calls [TriggerBoost](research.md) with source 5.
4. At `0x298302e` every met pair of ever-alive majors at peace receives one
   decay calculation. Grievances have a magnitude and a holder. Exact
   cancellation by a new grievance keeps the holder. Decay clears it at
   zero and leaves the change stamp and tension untouched. The opposite
   player's disable flag suppresses the calculation. Established governors
   at the holder's capital contribute at their respective turn intervals.
   Original capital occupation takes precedence over other cities for each
   direction. Only positive holder modifiers scale the combined signed
   change, with 32-bit multiplication and division toward zero.

No direct RNG draw occurs in these paths. Notification delivery, signal
subscribers, reports, visibility, unit expulsion, spy displacement and
society membership queries are supplied. Callbacks are synchronous and
must keep scanned collections valid. Localization and diagnostic logging
are outside the simulation.
