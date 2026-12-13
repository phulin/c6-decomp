# Spy operations

[State and bindings](../include/c6/spy_operations.hpp) · [Handlers](../src/spy_operations.cpp) · [Checks](../tests/spy_operations.cpp) · [Function records](functions/spy_operations.tsv)

## Evidence

The supplied Linux research in `c6-re/tools/linux/unit_wire_contracts_operations.py` identifies the Gain Sources, Sabotage Production and Siphon Funds hashes in serialized orders. The recorded `c6-re/artifacts/linux-operation-registry/native-1.json` gives these entries in a 63-slot registry. The archive test checks these five identities, forward and reverse lookups, slot count and absence of parameters. Its other definition rows are synthetic.

| Operation | Index | Hash | Vtable address point | Active CanStart |
|---|---:|---|---|---|
| Gain Sources | 41 | `0xed72b77d` | `0x3b028c0` | `0x2dbdf90` |
| Listening Post | 43 | `0xc70c4768` | `0x3b02ad0` | `0x2dbe700` |
| Sabotage Production | 45 | `0x09c1ecc1` | `0x3b02e00` | `0x2dc09d0` |
| Siphon Funds | 46 | `0x223eea54` | `0x3b02f10` | `0x2dc0de0` |
| Steal Tech Boost | 47 | `0xd8687469` | `0x3b03010` | `0x2dc11f0` |

The pinned Linux XP2 module's relocations place XP1 admission and shared start, update, completion, turn-start, resolution and deactivation functions in these tables. The [inventory](inventory.md) confirms dispatch through the operation manager. The remaining evidence is static disassembly and direct C++ tests with synthetic game state. There is no native gameplay trace comparison for these missions.

## Connect the managers

Create `spy_operations::Types` from the registry's definition collection and the turns column in that same order. Supply the two global parameters for cultural dominance and source duration. The world borrows [placement](teleport_operations.md) and [contact](contact.md) managers. Use the owner's [PlayerEspionage](espionage.md) for sources, notifications and mission history. Each entry in `World::units` binds a spy to its experience and starting unit. Its operation index is the same field read by Skip Turn and teleport checks.

Register `xp1::SpyGainSources` and `xp1::SpyListeningPost` with the [operation registry](unit_operations.md) before binding its contexts. Call `World::BindVisibility` to supply the contact manager's spy level, then `BindTurnStart` on each participating [UnitStart](unit_activation.md). The latter preserves an earlier fallback for other handlers. Keep the borrowed objects live, the unit and formation views synchronized, and the operation context's turn current. The `queued` and `interrupted` tests exercise this path from externally supplied orders.

## Gain Sources and Listening Post

* Both active handlers check unit type, unit and target locations, city status, idle espionage state, foreign ownership, alliance, minor civilization level, city center contamination and another matching mission at that location. Gain Sources also rejects positive remaining source turns. The shared versions omit the idle, minor and duplicate checks. A null unit preview succeeds. A missing unit definition bypasses the spy flag. Invalid target pointers or missing required city records fail closed where XP2 assumes valid pointers.
* The per-unit duration scan at `0x2c16475` skips **equal** operation indices. It returns the first different row's amount, or zero. Add the cultural dominance adjustment, then apply a positive total reduction to base turns using signed whole division by 100. Speed scaling follows. There is no minimum duration.
* Starting stores the resolved operation index and absolute end turn. Both missions refresh diplomatic visibility before reporting the start with the operation hash. Update finishes unit moves. CheckComplete leaves the queue active. The turn-start pass owns the deadline.
* Gain Sources waits if the owning city is missing. An alliance aborts the mission even before the deadline. Abort jumps to the center, wakes and resets the unit, sends two reports and requests notification. A due success wakes first, appends a source record, requests notification by location and clears the operation and end turn. The new record lasts the base turns times the duration multiplier scaled once for speed. Ordinary queue deactivation returns the unit to the center again and clears the remaining mission data.
* Listening Post grants visibility from the first eligible spy with this operation at the front of its queue. An expired post requests notification by unit, clears the operation and end turn, removes the front directly, resets, wakes, refreshes visibility and records result 5. Without a city, resolution only wakes and clears the operation and end turn. The separate deactivation path also removes the front directly before rechecking visibility for valid players.
* At `0x2da1960`, a true turn-start result still requests a manager pop. After a successful Listening Post this can remove the next queued order. During cancellation the handler's raw pop can leave an empty queue before `Manager::DeleteNode`. Native removal at `0x2da3170` matches a slot address. An empty queue has no matching slot, and the manager still clears the path cache. Direct tests cover empty and shifted slots.
* History stores the operation index, name index, target owner and city, city plot index, turn, result, level and the final integer argument. Results 2 and 4 defer reporting. Escape updates search backward for the latest name, operation, owner and city match, set the escape result and retain the higher level. District missions use the last integer for the gold amount or first technology index.

The tests check unchanged gameplay RNG seed and call count for these missions. There are no direct gameplay RNG calls in these paths. Host subscribers can have additional effects. Supply movement and ordinary placement services, district and fallout state, loaded definitions, and an optional override for lost-city removal. Notification delivery and event subscribers remain external. City names and localized text are excluded.

## District missions

Register `xp1::SpySabotageProduction`, `xp1::SpySiphonFunds` and `xp1::SpyStealTechBoost` before binding the operation contexts. Populate `Types::missions` with the resolved district index and probability columns for each operation hash. Provide the maximum spy level, source bonus, both player espionage records and live unit records for each spy. The `DistrictFixture` in the [tests](../tests/spy_operations.cpp) illustrates a complete setup with synthetic rules.

The shared handlers require a deployed spy and a foreign, non-allied city. A null actor fails. XP1 also rejects an active mission and minor targets. With a target output map, each valid district writes its plot index under native key `0x7341ab55`, modeled by `World::target_plots`. XP1 rejects duplicate operations at that district. Siphon Funds only checks duplicates when the output map is present, as seen at `0x2dc0fa5`. District lookup accepts replacements, and fallout uses the owner's buildable district type.

Start stores the operation index and deadline, jumps to the district, finishes movement, refreshes visibility and sends the start report. Update finishes moves again and CheckComplete leaves the order queued. Unit activation waits if the city is missing and aborts on alliance. Once due, resolution records the original district plot, the outcome, and the spy's level plus one when promotion is pending. Manager deactivation normally jumps to the center and clears mission state again. A spy awaiting escape keeps the district position, operation index and any carried loot, with a zero deadline. The escape route decision and subsequent escape roll remain outside these handlers.

### Mission effects

* **Siphon Funds** binds each target to the same `CityGold` account used for [tax](treasury.md). Before a positive deadline is due, take the floored city gold yield plus one, multiply by the current mission duration and add the spy’s signed balance. If the sum reaches two, subtract it from that balance. This keeps a negative amount and raises its magnitude only when the potential gain has increased by at least two. A nonpositive deadline still performs this check. A due turn skips the calculation. Success credits the spy owner’s treasury in Q8 and leaves a whole-gold debt on the city. Detected success flips the spy's balance positive and waits for escape before payment.
* **Steal Tech Boost** needs unfinished research. Visibility previews stop there. XP1 checks for a district even when unfinished and writes the district output before testing for a stealable technology. The shared handler requires a completed district. Both prefer the last eligible critical technology, then the last ordinary one. The shared selector iterates definition order. XP1 calls the [relations selector](relations.md) in initialized graph order. Bind `relations.technologies` and the two `relations.sources[].techs` to the graph and player records from starting grants. On success, reselect for each bonus and call [TriggerBoost](research.md) with source 4. Only the first technology goes into history. Detected success stores one technology on the spy without applying a boost.
* **Sabotage Production** requires a completed district with a pillageable building. The operation aborts if no eligible building remains, as Steal Tech Boost does if its last candidate disappears. Supply the same [damage rules](disaster_damage.md) as the target buildings. The handler repeatedly selects the most expensive eligible building and calls [SetPillaged](pillage.md) with no attacking player. This updates repair progress without damaging the district. Detected success still damages buildings and grants experience before escape. The implementation rejects an uneditable building that remains the first eligible candidate after pillaging.

### Outcomes and evidence

`ComputeNeededDieRoll` at `0x2be9530` adjusts the operation's base roll for levels, mission bonuses, sources, global modifiers, spies on home territory, a counterspy, nearby intact completed districts and city defense. Supply the active defense modifiers. The first deployed defender with Counterspy at the front of its queue qualifies within one hex, or farther away with whole-city coverage in the same city. Supply that operation's registry entry and queue, with `World::manager` resolving the defender when rewarded. Counterspy order issuance is separate.

XP2 builds six weights from the 216 possible totals of three six-sided dice. For a required roll of 12, the weights are 4, 16, 36, 25, 54 and 81. One gameplay RNG call selects a weighted result in ascending order. Additional draws can occur during promotion selection or inside subscribers. The tests exercise all six outcomes and check exact seeds and call counts. The branch assignments follow the pinned XP2 jump tables at `0x2f981e0`, `0x2f983a0` and `0x2f98550`.

| Result | Effects |
|---:|---|
| 0 | Award counter yields, request delayed destruction, report death and reward a counterspy if present. |
| 1 | Award counter yields, append to the defender's captivity list, move the spy off map indefinitely and reward a counterspy if present. |
| 2 | Sleep and request escape decisions without new loot. |
| 3 | Reset at the city center and notify the spy owner of failure. |
| 4 | Apply the mission's detected success effects, sleep and request escape decisions. |
| 5 | Apply immediate success, return to the center, grant experience below the level cap and reset. |

For results 0 and 1, the defender's per-level award sums matching amount/divisor rows in Q8, skipping nonpositive divisors. Scale positive awards for speed and multiply by the attacking spy's level. Load the yield definitions in collection order. At peace the defender also records a turn under promise type `0xc298a89c` before signaling. Incursion records live in `World::incursions` by target, foreign player and promise type. Bind `World::captivity` to [elimination](elimination.md) and the attacker's off-map callbacks to delayed removal. Keep the unit alive through reporting. An assisting counterspy returns to the center, earns experience, loses its front order and records its own success.

These checks compare registry metadata with an archive. Outcome, modifier, notification, production, research, treasury and RNG tests use constructed inputs. Localized strings, observer text events and external subscribers are excluded. The tests do not establish gameplay parity against a running engine.
