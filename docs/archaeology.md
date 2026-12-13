# Extract Artifact

The [function records](functions/archaeology.tsv) cover 31 implemented addresses and one partial start handler. Evidence comes from the pinned Linux XP2 build 15296837 disassembly and local inventory. The Linux research in `c6-re/docs/linux-unit-wire-contracts.md` identifies unit archaeology version 4. I found no matching action capture. The [checks](../tests/archaeology.cpp) use synthetic inputs and include no live engine comparison.

## Operation

Bind `archaeology::Register(registry, world)` before `registry.Bind(context)`. The handler uses hash `0x5c533acc` and the definition's collection index. The [unit registry](unit_operations.md) builds the request through the inherited argument reader. Flags and directive survive, with no parameter object or target.

At `0x2d9d8b0` both visibility modes check the unit definition's extraction flag and require a negative artifact record index. The supplied plot must contain an Antiquity Site or a Shipwreck. Only a Shipwreck needs the unit's sea flag. The effect reads the resolved boolean `Extract`, defaulting to false. Removing the effect writes its inverse. Movement, available museum slots and the choosing flag are absent from this handler's admission checks.

Execution at `0x2d9d990` uses the unit's current plot. The handler reports the start, calls [resource removal](harvest.md), stores the first matching record index, marks the unit as choosing and sends notification `0x6819cf98`. It then selects a Great Work type and creates a work credited to the record's first player. In another player's territory, peace triggers an incursion followed by a promise update for `0x1347b09f`. The unit change event precedes the extraction signal and movement exhaustion. The queue removes the node and leaves the action flag untouched.

A missing record or eligible type still consumes the deposit and leaves the choice pending. No work is created and no extraction signal fires. The caller must supply consistent records and definitions for a subsequent choice. A missing work index cannot address the Great Work list.

## Selection and player choice

`AssignArtifactType` at `0x295f870` requires a record before reading plot property `0x311d2410`. An override resolving by index or hash bypasses filtering and RNG. Otherwise the earlier chronology wins, with the second era winning ties. An unavailable era uses the era count minus one for comparison. The chosen era ID then filters artifact definitions with a resolved era. The game counts existing copies globally and draws uniformly from the least frequent types in collection order. The candidate count narrows to 16 bits. A single candidate still consumes one gameplay draw. An empty list consumes none.

Use the same [Great Work storage](relics.md) and gameplay RNG as the rest of the match. Supply the artifact object index, definition hash lookup, eras, plot overrides and historical records. Site generation remains external. The work's creation turn comes from the running game. Bind `unit_name` for the resolved name, which otherwise defaults to empty.

Supply `World::units` as stable player spans of live archaeology components in recycled slot order. Use full unit IDs and the home city and building from [training](training.md). Keep the spans current when rosters change. Bind `World::Choices(owner, effects)` to the [player operation manager](player_operations.md) through its `artifacts` pointer. Keep that returned object alive through processing. The external choice changes the first choosing unit's work provenance, then the existing player operation places the work, clears the pending indices and checks for retirement when the home building fills. The tests cover the entire sequence from queued extraction through delayed destruction.

The caller supplies live home buildings, the optional hero diversion, notification delivery, gameplay signal subscribers and the foreign owner's war, incursion and promise calls. The two local observer reports are omitted. The resource, visibility, movement and lifetime paths inherit their existing limitations.
