# Spy operations

## Evidence

The recorded `c6-re/artifacts/linux-operation-registry/native-1.json` gives these entries in a 63-slot registry.

| Operation | Index | Hash | Vtable address point | Active CanStart |
|---|---:|---|---|---|
| Counterspy | 39 | `0x886ffcd1` | `0x3b02480` | `0x2dba670` |
| Disrupt Rocketry | 40 | `0xc31647e8` | `0x3b02590` | `0x2dbab50` |
| Gain Sources | 41 | `0xed72b77d` | `0x3b028c0` | `0x2dbdf90` |
| Great Work Heist | 42 | `0x1cf0d742` | `0x3b029c0` | `0x2dbe290` |
| Listening Post | 43 | `0xc70c4768` | `0x3b02ad0` | `0x2dbe700` |
| Recruit Partisans | 44 | `0xd575985b` | `0x3b02cf0` | `0x2dbfae0` |
| Sabotage Production | 45 | `0x09c1ecc1` | `0x3b02e00` | `0x2dc09d0` |
| Siphon Funds | 46 | `0x223eea54` | `0x3b02f10` | `0x2dc0de0` |
| Steal Tech Boost | 47 | `0xd8687469` | `0x3b03010` | `0x2dc11f0` |
| Travel to a New City | 48 | `0xb2cca377` | `0x3b03120` | `0x2dc16e0` |
| Fabricate Scandal | 57 | `0x96b7df5a` | `0x3b02690` | `0x2dbaf70` |
| Foment Unrest | 58 | `0xa5d4e1a9` | `0x3b027b0` | `0x2dbcfa0` |
| Neutralize Governor | 59 | `0xc08a9ad9` | `0x3b02bd0` | `0x2dbe9d0` |
| Breach Dam | 62 | `0xf4921fdc` | `0x3b04070` | `0x2dc8df0` |

In the pinned Linux XP2 module, slots 39–48 pair XP1 admission with shared start handlers. Recruit Partisans has an XP1 resolver and building pillage override. Slots 57–59 have XP1 handlers throughout. The [inventory](inventory.md) confirms dispatch through the operation manager.

## Connect the managers

Its ID is `0x34668093`. The native initializer at `0x2be6300` clears the unsigned last read version, identified by the XP2 debug information. Post-load initialization leaves it alone.

The listener only runs where the mission dispatches a signal. Detected thefts that defer their loot until escape also defer their signal.

## Spy displacement

XP2 checks deployed units in slot order. It excludes delayed deaths, missing definitions, non-spies, missing plots and mismatches in the owning city’s complete component ID. An idle or escaping spy qualifies. The unit operation manager vtable entries at `0x3aff8f0` and `0x3aff948` resolve the two calls before mission reset to `Clear` and `SetActivityType` with Awake. A missing capital requests delayed destruction without a mission casualty or notification. Otherwise the existing placement path moves the spy immediately and requests notification `0xb89fc9cc` at its resulting location. The reason changes only the excluded localized text. There is no direct RNG draw.

## Travel to a new city

Travel uses the [espionage manager](espionage.md) for destination ownership, delayed destruction and the later return.

* A visibility preview requires a deployed spy. Execution also requires movement and a city origin. XP1 checks that the spy has no active mission. An explicit destination checks alliances first. Without coordinates, `World::target_plots` receives a nonempty list in living player and city order.
* Both destination tests accept the spy's own cities immediately, even the current city. A missing team on either side also succeeds immediately. Other foreign cities must be on a different team, at a different location and pass placement with option 1. The base operation accepts major civilizations. XP1 adds minor civilizations.
* At `0x2be99f0`, travel time starts at 100 and takes the smallest nonnegative travel time among completed districts, including replacements. At `0x2be9ab0`, establishment in a foreign city takes the operation's base turns reduced by a positive establishment percentage capped at 100. Truncate the percentage calculation before scaling. Scale each duration separately, then add both to the current turn. The handler's generic duration preview uses the usual espionage reductions instead.
* Start saves the spy for return, requests delayed destruction, refreshes visibility on the previous plot owner and reports once. The unit deadline and start flags are untouched. A separate turn-start path for an already deployed spy waits for an owning city, aborts on alliance and otherwise places the spy at the stored destination when due. It clears the mission, deadline and destination and finishes moves.

## Counterspy

The district placement record uses the plot's city ID and district state.

* Counterspy requires a friendly origin city and a spy on a city plot. A missing unit definition bypasses the spy flag. XP1 rejects minor owners and busy spies before a visibility preview. Neither handler checks remaining movement here.
* The target list instead scans city districts in order, excluding wonders, incomplete or contaminated districts and internal districts. XP1 also skips districts with another Counterspy mission underway. Completion, fallout and duplicate checks belong to the list path.
* Start reports before placement and finishes moves. A missing operation definition requests removal at that point. Otherwise it sets the operation and deadline using speed-scaled base turns, refreshes visibility on the new plot owner, marks the action and reports a second time. The preview can show a shorter duration. Update spends movement and CheckComplete keeps the order queued.
* At the deadline a guard returns to the city center, wakes, resets and records result 5 with the original plot and current level. A missing city only wakes the unit and clears operation and deadline. Deactivation repeats the jump, wake and reset and delegates to the base handler. Losing the city on that path invokes the kill boundary with the invalid operation sentinel.

The three modifier effects take resolved arguments. `ReductionPercent` and `Amount` default to zero and use signed Q8 arithmetic shifts. Removal subtracts the stored integer. `EntireCity` defaults to true and removal writes the opposite flag.

## Gain Sources and Listening Post

* Both active handlers check unit type, unit and target locations, city status, idle espionage state, foreign ownership, alliance, minor civilization level, city center contamination and another matching mission at that location. Gain Sources also rejects positive remaining source turns. The shared versions omit the idle, minor and duplicate checks. A null unit preview succeeds. A missing unit definition bypasses the spy flag. Invalid target pointers or missing required city records fail closed where XP2 assumes valid pointers.
* The per-unit duration scan at `0x2c16475` skips **equal** operation indices. It returns the first different row's amount, or zero. Speed scaling follows. There is no minimum duration.
* Starting stores the resolved operation index and absolute end turn. Both missions refresh diplomatic visibility before reporting the start with the operation hash. Update finishes unit moves. CheckComplete leaves the queue active. The turn-start pass owns the deadline.
* Gain Sources waits if the owning city is missing. An alliance aborts the mission even before the deadline. Abort jumps to the center, wakes and resets the unit, sends two reports and requests notification. A due success wakes first, appends a source record, requests notification by location and clears the operation and end turn. The new record lasts the base turns times the duration multiplier scaled once for speed. Ordinary queue deactivation returns the unit to the center again and clears the remaining mission data.
* Listening Post grants visibility from the first eligible spy with this operation at the front of its queue. An expired post requests notification by unit, clears the operation and end turn, removes the front directly, resets, wakes, refreshes visibility and records result 5. Without a city, resolution only wakes and clears the operation and end turn. The separate deactivation path also removes the front directly before rechecking visibility for valid players.
* At `0x2da1960`, a true turn-start result still requests a manager pop. After a successful Listening Post this can remove the next queued order. During cancellation the handler's raw pop can leave an empty queue before `Manager::DeleteNode`. Native removal at `0x2da3170` matches a slot address. An empty queue has no matching slot, and the manager still clears the path cache.
* History stores the operation index, name index, target owner and city, city plot index, turn, result, level and the final integer argument. Results 2 and 4 defer reporting. Escape updates search backward for the latest name, operation, owner and city match, set the escape result and retain the higher level. District missions use the last integer for the gold amount, first technology index or Great Work list index.

## XP1 city missions

Zero-initialized fields do not indicate stock values.

Each order needs a deployed idle spy, a foreign city plot and no matching mission there from the same player. Start sets the operation and deadline, refreshes visibility and reports. Update finishes moves. CheckComplete keeps the order active. None of the three turn-start handlers rechecks alliances or contamination. Losing the owning city at resolution wakes the spy and clears the operation and deadline without rolling.

The XP2 dispatch tables at `0x2f99170`, `0x2f99380` and `0x2f99750` use the [six shared outcomes](#outcomes-and-evidence) with the capture exception below. Both successes apply the effect, signal and grant experience. Undetected spies jump to the center before promotion, then reset and wake. The acting player receives a unit notification before affected players receive location notifications. Detected spies begin escape after these requests. History uses the entry plot and −1 for the extra value.

### Fabricate Scandal

At `0x2dbb4dc` a capture roll on a minor city plot becomes a death, including in history. No second roll occurs.

At `0x2dbb688` and `0x2dbb973` the first virtual call removes rival major governors from this city without adding neutralization turns. The next removes rival envoys. Only players in this second result receive the loss notification. The budget is the base amount plus the spy's level times the per-level amount. XP2 compares this against effective rival tokens, including virtual tokens, and applies negative changes to raw tokens. If the budget covers the total, each positive rival holding is removed in living major order.

Otherwise `DistributeEnvoyRemoval` at `0x2dbc1b0` records each rival's effective total before allocating losses. Reduce a sole leader toward the runner-up. Remove one from every tied leader when the remaining budget permits. The native loop assumes consistent rosters and totals.

### Foment Unrest

This order excludes allied and minor targets and permits fallout. Only the deadline gates resolution. At `0x2dbdca0`, compute each change as its signed base plus the current level times its signed increment, then convert each to Q8. Change loyalty first, including any transfer selection at zero. Change the spy owner's accumulated identity second. A Free City can accumulate that identity from a major player. An ordinary major city only changes loyalty.

### Neutralize Governor

This order excludes allied and minor targets. The target owner's governor manager must have a governor assigned to this city, and the center must be uncontaminated. Losing the assigned governor aborts even before the deadline. At `0x2dbf8f0`, scale the sum of the base duration and the spy's current level for game speed. A positive duration and editable governor trigger unassignment with removal reporting, then add the scaled duration to any existing neutralization turns. A nonpositive duration returns the assigned governor unchanged.

The registry archive covers metadata.

## Spy Zombify

Registration at `0x2d77f11` uses the spy world and loaded definition. The 16-byte DWARF class derives from SpyBaseHandler.

A deployed spy can target a foreign non-allied city, including a minor. Busy state, duplicates and fallout do not block this handler. Start uses the district mission sequence. Turn start waits for an owning city. An alliance abort at `0x2db68be` falls through to the deadline check, so a reset deadline can resolve immediately.

The six entries at `0x2f987d0` use the shared spy outcomes. A capture on a minor city becomes a death. Both successes spawn first, grant experience and request notifications by unit and then location. The undetected spy returns to the center before gaining experience, wakes and resets. The detected spy enters escape after notification. There is no generic success signal. Mission history retains the original plot and extra value −1.

The handler reads `SPY_OPERATION_CHANCE_TO_SPAWN_ZOMBIE` from the definition property map. A nonpositive value, missing `UNIT_MODE_ZOMBIE` or empty living barbarian roster skips spawning. The handler snapshots all worked city plots in CityHexspace order, including the center when worked. Formation validation uses 0x10 and INT32_MAX. Only result 2 moves it again with options 1 and validation 0. If both placement attempts fail, the created unit remains in its roster off-map.

## District missions

The shared handlers require a deployed spy and a foreign, non-allied city. A null actor fails. XP1 also rejects an active mission and minor targets. Each valid district writes its plot index under key `0x7341ab55` in the target output map. XP1 rejects duplicate operations at that district. Disrupt Rocketry, Recruit Partisans and Siphon Funds only check duplicates when the output map is present, as seen at `0x2dbad30`, `0x2dbfc85` and `0x2dc0fa5`. District lookup accepts replacements, and fallout uses the owner's buildable district type.

Start stores the operation index and deadline, jumps to the district, finishes movement, refreshes visibility and sends the start report. Update finishes moves again and CheckComplete leaves the order queued. Unit activation normally waits if the city is missing and aborts on alliance. Disrupt Rocketry and Recruit Partisans have exceptions described below. Manager deactivation normally jumps to the center and clears mission state again. A spy awaiting escape keeps the district position, operation index and any carried loot, with a zero deadline.

### Mission effects

* If the sum reaches two, subtract it from that balance. This keeps a negative amount and raises its magnitude only when the potential gain has increased by at least two. A nonpositive deadline still performs this check. A due turn skips the calculation. Success credits the spy owner’s treasury in Q8 and leaves a whole-gold debt on the city. Detected success flips the spy's balance positive and waits for escape before payment.
* **Steal Tech Boost** needs unfinished research. Visibility previews stop there. XP1 checks for a district even when unfinished and writes the district output before testing for a stealable technology. The shared handler requires a completed district. Both prefer the last eligible critical technology, then the last ordinary one. The shared selector iterates definition order. XP1 calls the [relations selector](relations.md) in initialized graph order. On success, reselect for each bonus and call [TriggerBoost](research.md) with source 4. Only the first technology goes into history. Detected success stores one technology on the spy without applying a boost.
* **Sabotage Production** requires a completed district with a pillageable building. The operation aborts if no eligible building remains, as Steal Tech Boost does if its last candidate disappears. The handler repeatedly selects the most expensive eligible building and calls [SetPillaged](pillage.md) with no attacking player. This updates repair progress without damaging the district. Detected success still damages buildings and grants experience before escape.

### Disrupt Rocketry

Both handlers require a completed district and reject contamination. If any districts match the required type exactly, at least one must be intact. The turn-start check at `0x2daeab0` aborts on missing city, missing district reference, all targets pillaged or alliance. It skips the fallout recheck. Both successful outcomes call [district pillage](pillage.md) at the spy’s tile with actor and transfer set to −1. Buildings stay intact. The mission signal precedes promotion and notification. Undetected success returns to the center before promotion.

### Breach Dam

The XP2 catalog cited in [eras](eras.md) has eight base turns and probability columns 15, 1, 3 and 1.

At `0x2dc8df0` admission requires a foreign, non-allied city and the first matching district, including replacements. That district must be complete, intact and free of contamination. The same check applies to previews. This handler permits minor cities, active mission state and duplicate targets. The optional output contains one plot index. At each turn start, check the dam again before the deadline. Contamination or damage aborts immediately. A new alliance leaves the order in progress. Missing city records fail the dam check where XP2 presumes a valid pointer.

At `0x2dc9c00` both successes first pillage the district at the spy's location with actor and transfer −1. Then look up the spy's current plot again and damage structures along **each** associated river. Overlapping floodplains can repeat damage to the same plot, including the dam.

The success signal follows damage. The undetected spy jumps to the center before gaining experience, resetting and waking. The detected spy gains experience on the dam and starts escaping after notification. The spy owner receives a unit notification and the defender receives the spy's location at notification time. The jump table at `0x2f9ab60` confirms the four failure paths shared with the other missions. History retains the original plot and −1 for the extra value.

### Great Work Heist

At `0x2db1070` scan buildings on the district plot in definition order and then their slots in ascending order. The first work with a compatible vacancy in any of the spy owner’s cities wins. The turn-start check reselects and aborts if the last candidate disappears. Success reselects at the spy’s actual location. Result 4 stores the list index on the escaping spy, leaving the original slot occupied. Result 5 clears the first matching source slot and calls the recipient’s `AddGreatWork` before signaling, leaving creator data intact. Without a candidate at resolution, result 5 still returns and grants experience. Both successes use the selected list index in history, or −1 if absent.

### Recruit Partisans

Recruitment requires a completed district, no contamination and no pillaged district of the exact target type in the city. A district’s city ID comes from its plot. At `0x2db2148` and `0x2db2178`, an alliance and an ineligible district can each abort the mission. Both paths continue to the deadline check. Since abort sets the deadline to zero and jumps to the center, XP1 can roll and apply effects there in the same activation. The shared resolver at `0x2db22f0` simply returns.

The active XP1 resolver at `0x2dbfda0` starts with rebellion level two, subtracts one for the original owner and adds one if loyalty is strictly below half the maximum. Divide the integer maximum before converting to Q8. A detected spy still gains experience.

At `0x2877900` each matching row requests one choice per creation attempt. The excluded tags include the row’s optional forbidden tag followed by the major-civilization-only tag. A choice of −1 skips the attempt. A successful relocation finishes moves and signals. Failure calls [immediate removal](unit_lifetime.md).

### Outcomes and evidence

`ComputeNeededDieRoll` at `0x2be9530` adjusts the operation's base roll for levels, mission bonuses, sources, global modifiers, spies on home territory, a counterspy, nearby intact completed districts and city defense. The [Counterspy](#counterspy) handler can populate that queue from a coordinate order.

For a probability query, `GetResultProbability` maps an operation index through the handler registry. Gain Sources and Listening Post return Q8 one only for result 5. The ten offensive operations and Zombify divide the requested result weight by 216 in single precision and truncate to Q8. Other handlers return Q8 one for any result. No draw occurs. The table dispatch at `0x2be6620` accepts Zombify.

XP2 builds six weights from the 216 possible totals of three six-sided dice. For a required roll of 12, the weights are 4, 16, 36, 25, 54 and 81. One gameplay RNG call selects a weighted result in ascending order. Additional draws can occur during promotion selection or inside subscribers. The branch assignments follow the pinned XP2 jump tables at `0x2f97b30`, `0x2f97e30`, `0x2f981e0`, `0x2f983a0`, `0x2f98550` and `0x2f99940`.

| Result | Effects |
|---:|---|
| 0 | Award counter yields, request delayed destruction, report death and reward a counterspy if present. |
| 1 | Award counter yields, append to the defender's captivity list, move the spy off map indefinitely and reward a counterspy if present. |
| 2 | Sleep and request escape decisions without new loot. |
| 3 | Reset at the city center and notify the spy owner of failure. |
| 4 | Apply the mission's detected success effects, sleep and request escape decisions. |
| 5 | Apply immediate success, return to the center, grant experience below the level cap and reset. |

For results 0 and 1, the defender's per-level award sums matching amount/divisor rows in Q8, skipping nonpositive divisors. Scale positive awards for speed and multiply by the attacking spy's level. At peace the defender also records a turn under promise type `0xc298a89c` before signaling. The defending player’s [diplomacy component](diplomacy_actions.md) owns these records, keyed by foreign player and promise type. An assisting counterspy returns to the center, earns experience, loses its front order and records its own success.

Localized strings, observer text events and external subscribers are excluded.

## Modifiers and player events

The [additional function records](functions/spy_modifiers.tsv) cover the player, unit, effects, and escape functions. The Linux operation registry archive identifies the mission types. It provides no outcome trace for these additions.

XP2 converts numeric arguments by shifting right eight bits, so −1 in raw Q8 produces −1 whole. The player offense flag and unit offensive flag default to true. The promotion defense flag defaults to false. Two effects read the unit operation definitions without using a returned row, which assumes initialized definitions.

* The offensive time effect visits every flagged operation in collection order. Operation chance rows accumulate on the first matching operation and side. Subtraction visits every matching row and drops zero results. The full unit reset clears both lists, the mission, route, loot and promotion counters. The ordinary end-of-mission reset preserves the modifiers.
* At `0x2af3090`, removing a counterspy award deletes the first row matching **any** of yield, amount or divisor. The three equality branches converge at `0x2af3146`. Target city yield adjustments keep their row when the percentage reaches zero. On a matching success signal, each row reads the live city's yield and applies the signed percentage with a 64-bit intermediate and division toward zero. [GrantYield](starting_grants.md) receives the resulting Q8 amount without speed scaling.
* The emergency effect at `0x23aeac0` resolves its owner through the [diplomatic collection](diplomatic_collections.md) interface. It examines layer 2 at the city center and calls `CaptureSpy` for each valid unit of the target player, despite its name. Missing emergency interfaces fail, missing emergency instances succeed, and removal returns false.

## Escape resolution

1. An absent plot stops resolution without clearing the escape flag or drawing. Otherwise the flag clears before police placement. XP2 finds the longest positive travel time across all district definitions. Each completed local district with positive time has weight one plus this maximum minus its travel time. No city or no positive maximum skips the draw. A positive maximum with an empty local pool still draws with bound zero and selects index zero, following `0x2bea460` and `0x2704cc0`.
2. Subtract the escape boost and the level above one times its modifier from the base threshold. Also subtract the signed police modifier for a correct choice. The preview accepts a counterspy level modifier. Resolution passes a null counterspy. The six weights are the counts of three-die totals below the threshold minus two, the next two totals, the threshold and above, then three zeros. A threshold of 12 gives 81, 54, 81, 0, 0, 0. Selection consumes one gameplay draw even with a single positive weight. XP2 has no clamp here.
3. Death and capture pay counter yields first. Capture at a minor player's city center becomes death. Success applies the first available loot in the order positive gold, stolen technology, Great Work. Only a loot award dispatches the corresponding detected success and attempts promotion. Send notices to the spy owner and the target city's owner. Schedule a return to the capital using the district's unscaled travel time. If no capital exists, request delayed destruction.
4. Wake the spy, update the matching mission history including pending promotion, then clear its operation index.

The mission draw, police draw and escape draw leave seed 2818548041 after three calls. These are checks of reconstructed state and RNG against the statically traced operations.
