# Gain Sources and Listening Post

[State and bindings](../include/c6/spy_operations.hpp) · [Handlers](../src/spy_operations.cpp) · [Checks](../tests/spy_operations.cpp) · [Function records](functions/spy_operations.tsv)

## Evidence

The supplied Linux research in `c6-re/tools/linux/unit_wire_contracts_operations.py` identifies the Gain Sources hash in serialized orders. The recorded `c6-re/artifacts/linux-operation-registry/native-1.json` gives these entries in a 63-slot registry. The archive test checks these two identities, forward and reverse lookups, slot count and absence of parameters. Its other definition rows are synthetic.

| Operation | Index | Hash | Vtable address point | Active CanStart |
|---|---:|---|---|---|
| Gain Sources | 41 | `0xed72b77d` | `0x3b028c0` | `0x2dbdf90` |
| Listening Post | 43 | `0xc70c4768` | `0x3b02ad0` | `0x2dbe700` |

The pinned Linux XP2 module's relocations place XP1 admission and shared start, update, completion, turn-start, resolution and deactivation functions in these tables. The [inventory](inventory.md) confirms dispatch through the operation manager. The remaining evidence is static disassembly and direct C++ tests with synthetic game state. There is no native gameplay trace comparison for either mission.

## Connect the managers

Create `spy_operations::Types` from the registry's definition collection and the turns column in that same order. Supply the two global parameters for cultural dominance and source duration. The world borrows [placement](teleport_operations.md) and [contact](contact.md) managers. Use the owner's [PlayerEspionage](espionage.md) for sources, notifications and mission history. Each entry in `World::units` binds a spy to its experience and starting unit. Its operation index is the same field read by Skip Turn and teleport checks.

Register `xp1::SpyGainSources` and `xp1::SpyListeningPost` with the [operation registry](unit_operations.md) before binding its contexts. Call `World::BindVisibility` to supply the contact manager's spy level, then `BindTurnStart` on each participating [UnitStart](unit_activation.md). The latter preserves an earlier fallback for other handlers. Keep the borrowed objects live, the unit and formation views synchronized, and the operation context's turn current. The `queued` and `interrupted` tests exercise this path from externally supplied orders.

## Mission rules

* Both active handlers check unit type, unit and target locations, city status, idle espionage state, foreign ownership, alliance, minor civilization level, city center contamination and another matching mission at that location. Gain Sources also rejects positive remaining source turns. The shared versions omit the idle, minor and duplicate checks. A null unit preview succeeds. A missing unit definition bypasses the spy flag. Invalid target pointers or missing required city records fail closed where XP2 assumes valid pointers.
* The per-unit duration scan at `0x2c16475` skips **equal** operation indices. It returns the first different row's amount, or zero. Add the cultural dominance adjustment, then apply a positive total reduction to base turns using signed whole division by 100. Speed scaling follows. There is no minimum duration.
* Starting stores the resolved operation index and absolute end turn. Both missions refresh diplomatic visibility before reporting the start with the operation hash. Update finishes unit moves. CheckComplete leaves the queue active. The turn-start pass owns the deadline.
* Gain Sources waits if the owning city is missing. An alliance aborts the mission even before the deadline. Abort jumps to the center, wakes and resets the unit, sends two reports and requests notification. A due success wakes first, appends a source record, requests notification by location and clears the operation and end turn. The new record lasts the base turns times the duration multiplier scaled once for speed. Ordinary queue deactivation returns the unit to the center again and clears the remaining mission data.
* Listening Post grants visibility from the first eligible spy with this operation at the front of its queue. An expired post requests notification by unit, clears the operation and end turn, removes the front directly, resets, wakes, refreshes visibility and records result 5. Without a city, resolution only wakes and clears the operation and end turn. The separate deactivation path also removes the front directly before rechecking visibility for valid players.
* At `0x2da1960`, a true turn-start result still requests a manager pop. After a successful Listening Post this can remove the next queued order. During cancellation the handler's raw pop can leave an empty queue before `Manager::DeleteNode`. Native removal at `0x2da3170` matches a slot address. An empty queue has no matching slot, and the manager still clears the path cache. Direct tests cover empty and shifted slots.
* History stores the operation index, name index, target owner and city, city plot index, turn, result, level and the final integer argument. Results 2 and 4 defer reporting. Escape updates search backward for the latest name, operation, owner and city match, set the escape result and retain the higher level. The meaning of the last integer remains unresolved.

The tests check unchanged gameplay RNG seed and call count for these missions. There are no direct gameplay RNG calls in these paths. Host subscribers can have additional effects. Supply movement and ordinary placement services, district and fallout state, loaded definitions, and the lost-city kill callback. Notification delivery and event subscribers remain external. City names and localized text are excluded. The escape roll, capture and other mission types remain outside this implementation.
