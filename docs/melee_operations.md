# Move To melee attacks

[Native function records](functions/melee_operations.tsv) cover the unit-on-unit path from Move To. The [ranged combat world](ranged_operations.md) owns the shared dispatch, actors and results. The [melee checks](../tests/melee_operations.cpp) bind a live operation manager, movement roster, unit health and XP, plot occupants and delayed destruction.

## Executing an order

Set the finder on the attacker's `skip_turn::MoveServices`, call `BindPlacement` with that formation's live placement rules, then call `combat_world.BindMoveTo(moves)`. This installs the two attack tests and the execution callback used by `MoveTo::Update` at `0x2da4506`, `0x2da4651` and `0x2da467e`. Use the normal Move To request with parameter modifier bit 0x10. The world, actors, operations and formations must stay alive through resolution, including after a delayed kill.

* Supply the same actor bindings as for ranged attacks. Movement holds resolved strengths for targeting and XP. Health contains the [base strength inputs](combat.md), formation class, owner, component ID, major status and wound state. Keep both views current. The placement queries must see immediate changes to occupancy after each kill. Bind health effects to the [unit lifetime manager](unit_lifetime.md) to remove delayed deaths from the map.
* Supply the layer IDs in map order in `World::layers`. An empty list models one layer. The defender count ignores the player argument and includes all live combat units across layers. It can optionally count units with religious strength. Defender selection for a physical attack uses the attacker's layer.
* The attack test requires attacks remaining, permission to attack and a formation placement result of exactly one with option 1. Religious targeting precedes a defensible district, then a physical defender. Selection flags 9 or 25 include noncombat units and can exclude air. Actual execution selects again. Direct `AttackInto` calls assume the caller has already tested legality.
* Religious and district attack execution require `other_attack`. A physical attack against a civilian first attempts capture. Failure requests 100 damage and defeat effects. A clear target can then receive an ordinary formation move. This branch skips attack decrement and the combat exchange.

## Exchange and aftermath

The defender's automation ends before generation. The attacker's fortification and automation end after generation. Pending movement completes before resolution. Melee calls the existing damage calculation inside the proposal lifetime. Supply terrain, adjacency, proposal effects and other bonuses through `World::modifiers`. Execution passes null results to the modifier calculations. Civilian formation class skips both proposal and damage draws.

Melee XP starts at two, adds one for the attacker and adds the base strength ratio with the same ceilings and cap as ranged. Both XP calls use defender cumulative damage against the stock 100 HP threshold for the kill bonus. XP is calculated before retreat adjustments. The attacker's retreat flag sets the Move To output even when the supplied plot search found no escape.

Damage, XP and joint-war awards each visit the defender first. The death path can emit relic, defeat and notification calls. Combat capture requires the proposal allowance and matching domains. The host resolves capture type and attempt. The attacker's queue clears before the defender's. A surviving attacker pays a directed movement cost with zero remaining budget in the cost query. A second combat defender in any layer, an obstructing visible enemy or an enemy defensible district can prevent advance. A blocked attack charges the attacker alone. An advance charges the formation and checks remaining occupants in reverse for capture and religious effects.

Local visibility before damage selects between individual placement and formation placement. The individual path uses placement options 1 and validation 0 for the attacker. Other members use 3 and 1. The ordinary placement implementation covers adjacent land with stable visibility. Supply exceptional placement, including same-plot placement after a successful combat capture, through the full Set binding. The shared resolver decrements attacks and can exhaust formation movement after the last attack.

The winner can heal through instance ChangeDamage after the supplied kill-point effects. The remaining post-combat effects, including loyalty, religious spread and reward grants, use callbacks. Bind `melee_operations::War` to update the two players' diplomacy counters for unit combat. It requires declaration points, era warmonger value and player multipliers. Without the binding the weariness step remains external. Retreat search and relocation, forced retreat, capture, joint-war awards, proposals, notification delivery and signal subscribers require host services. No strategy, animation or final disposal is modeled here.

## Evidence

Starting references under the local c6-re Linux evidence directory include `civilian-capture-attack-into-source.json`, `winning-combat-advance-source.txt` and `wartime-unit-melee-weariness-source.md`. The addresses, branches, call arguments and stock constants were checked against the pinned Linux XP2 binary and base gameplay parameters.

The two cases use `legal-combat-native-8521.json` and `winning-combat-native-7279.json` with frozen native action directories `d8c81c9` and `1f58ce70`. Warrior (0, 131073) attacks Warrior (63, 65536) at (18, 12) from (17, 11) on a 44×26 map. The comparison checks an FNV-1a fingerprint of the 40-byte command body and both 18-byte gameplay RNG records. Move To is runtime slot 19, request flags are zero and the location modifier is 16. The seed and call count change from `0xb3d48262`, 601 to `0x327884b0`, 603.

| Initial defender damage | Final defender damage | Attacker damage | Attacker XP | Final attacker plot |
|---|---|---|---|---|
| 0 | 18 | 36 | 4 | (17, 11) |
| 90 | 100 | 25 | 5 | (18, 12) |

Both attacks leave zero movement and attacks, with the formation marked moved. The wounded defender has delayed death set and an invalid plot after removal. Compared unit offsets include coordinates 28 and 32, damage 65, movement 77, attacks 81, delayed death 123 and attacker XP 2192. Formation offsets include coordinates 8 and 12, movement 20 and moved flag 33.

These are selected field comparisons with supplied setup. The unwounded defender's net strength advantage of eight is inferred from the damage and known draws, represented as a plot bonus. The checks do not independently verify that bonus or its composition. Other branches and callback ordering have synthetic checks. No live engine run or whole-state comparison was performed.
