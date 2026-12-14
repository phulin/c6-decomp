# Spy operations

[State and bindings](../include/GameCore/Unit/Espionage.hpp) · [Handlers](../src/GameCore/Unit/Espionage.cpp) · [Checks](../tests/GameCore/Unit/Espionage.cpp) · [Function records](functions/spy_operations.tsv)

## Evidence

The supplied Linux research in `c6-re/tools/linux/unit_wire_contracts_operations.py` identifies the Gain Sources, Disrupt Rocketry, Sabotage Production and Siphon Funds hashes in serialized orders. The recorded `c6-re/artifacts/linux-operation-registry/native-1.json` gives these entries in a 63-slot registry. The archive test checks fourteen identities, forward and reverse lookups, slot count and parameter presence. Its other definition rows are synthetic. The supplied `c6-re/evidence/linux/unit-wire-contracts-operations.json` identifies single-location parameters for Counterspy and Travel to a New City.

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

In the pinned Linux XP2 module, slots 39–48 pair XP1 admission with shared start handlers. Recruit Partisans has an XP1 resolver and building pillage override. Slots 57–59 have XP1 handlers throughout. The [inventory](inventory.md) confirms dispatch through the operation manager. The remaining evidence is static disassembly and direct C++ tests with synthetic game state. There is no native gameplay trace comparison for these missions.

## Connect the managers

For the `ESPIONAGE` rule factory, return a `Simulation::SpyOperations::EspionageRules`. Its ID is `0x34668093`. The native initializer at `0x2be6300` clears the unsigned last read version, identified by the XP2 debug information. Post-load initialization leaves it alone. The gameplay bindings and live state belong to `World` and the player and unit managers.

Create `Simulation::SpyOperations::Types` from the registry's definition collection and the turns column in that same order. Supply the two global parameters for cultural dominance and source duration. The world borrows [placement](teleport_operations.md) and [contact](contact.md) managers. Use the owner's [PlayerEspionage](espionage.md) for sources, notifications and mission history. Each entry in `World::units` binds a spy to its experience and starting unit. Its operation index is the same field read by Skip Turn and teleport checks.

Register `xp1::SpyGainSources` and `xp1::SpyListeningPost` with the [operation registry](unit_operations.md) before binding its contexts. Call `World::BindVisibility` to supply the contact manager's spy level, then `BindTurnStart` on each participating [UnitStart](unit_activation.md). The latter preserves an earlier fallback for other handlers. Keep the borrowed objects live, the unit and formation views synchronized, and the operation context's turn current. The `queued` and `interrupted` tests exercise this path from externally supplied orders.

To process the espionage dedication, bind `World::eras` to the live [era manager](eras.md). The ten offensive mission signals call its success listener, the [player espionage](espionage.md#initialization-and-signals) subscribers, then any supplied `World::signal` callback. This relative order with external subscribers is a host convention. The listener only runs where the mission dispatches a signal. Detected thefts that defer their loot until escape also defer their signal.

## Spy displacement

Bind `World::BindAllianceDisplacement` to install the [alliance](relations.md) displacement effect. Supply both players’ city sources. Each call targets the visitor’s spies in one city. Set `Initializer::operation_worlds->spies` to the same world for [city transfers](city_transfer.md). After religious conquest, the new city displaces spies belonging to every living major, including its new owner. Destruction outside transfer uses the same pass before city removal. Bind the city world to the spy world's plot yields so ownership changes reach the district plots. The separate [player capture listener](espionage.md#initialization-and-signals) still needs the capture signal.

XP2 checks deployed units in slot order. It excludes delayed deaths, missing definitions, non-spies, missing plots and mismatches in the owning city’s complete component ID. An idle or escaping spy qualifies. The unit operation manager vtable entries at `0x3aff8f0` and `0x3aff948` resolve the two calls before mission reset to `Clear` and `SetActivityType` with Awake. Bind `World::manager` and the player's `capital` and `destroy` callbacks. A missing capital requests delayed destruction without a mission casualty or notification. Otherwise the existing placement path moves the spy immediately and requests notification `0xb89fc9cc` at its resulting location. The reason changes only the excluded localized text. There is no direct RNG draw.

The Linux research in `c6-re/tools/linux/small_fixture_city_raze.py` names the destruction hook. The displacement checks use synthetic state and the pinned XP2 disassembly, without a recorded trace of these outcomes.

## Travel to a new city

Register `xp1::SpyTravelNewCity` and load `Types::district_travel` in district definition order. Use `SpyTravelNewCity::MakeRequest` or the registry's coordinate arguments. Travel uses the [espionage manager](espionage.md) for destination ownership, delayed destruction and the later return. Bind its city lookup, capital, destruction and creation services to the same world.

* A visibility preview requires a deployed spy. Execution also requires movement and a city origin. XP1 checks that the spy has no active mission. An explicit destination checks alliances first. Without coordinates, `World::target_plots` receives a nonempty list in living player and city order. This path omits the alliance check.
* Both destination tests accept the spy's own cities immediately, even the current city. A missing team on either side also succeeds immediately. Other foreign cities must be on a different team, at a different location and pass placement with option 1. The base operation accepts major civilizations. XP1 adds minor civilizations.
* At `0x2be99f0`, travel time starts at 100 and takes the smallest nonnegative travel time among completed districts, including replacements. At `0x2be9ab0`, establishment in a foreign city takes the operation's base turns reduced by a positive establishment percentage capped at 100. Truncate the percentage calculation before scaling. Scale each duration separately, then add both to the current turn. The handler's generic duration preview uses the usual espionage reductions instead.
* Start saves the spy for return, requests delayed destruction, refreshes visibility on the previous plot owner and reports once. The unit deadline and start flags are untouched. A separate turn-start path for an already deployed spy waits for an owning city, aborts on alliance and otherwise places the spy at the stored destination when due. It clears the mission, deadline and destination and finishes moves.

## Counterspy

Register `xp1::SpyCounterspy` and supply the [district map](training.md) and live city district lists. Keep each district's plot, owning city ID and type synchronized. The district placement record uses the plot's city ID and district state. Supply ordinary placement services or a validation callback. Both location orders use the same optional target output as district missions.

* Counterspy requires a friendly origin city and a spy on a city plot. A missing unit definition bypasses the spy flag. XP1 rejects minor owners and busy spies before a visibility preview. Neither handler checks remaining movement here.
* An explicit order checks the target district's numeric city ID against the spy's current plot, excludes wonders and internal districts and checks placement with option 1. The target list instead scans city districts in order, excluding wonders, incomplete or contaminated districts and internal districts. XP1 also skips districts with another Counterspy mission underway. Completion, fallout and duplicate checks belong to the list path.
* Start reports before placement and finishes moves. A missing operation definition requests removal at that point. Otherwise it sets the operation and deadline using speed-scaled base turns, refreshes visibility on the new plot owner, marks the action and reports a second time. The preview can show a shorter duration. Update spends movement and CheckComplete keeps the order queued.
* At the deadline a guard returns to the city center, wakes, resets and records result 5 with the original plot and current level. A missing city only wakes the unit and clears operation and deadline. Deactivation repeats the jump, wake and reset and delegates to the base handler. Losing the city on that path invokes the kill boundary with the invalid operation sentinel.

The three modifier effects take resolved arguments. `ReductionPercent` and `Amount` default to zero and use signed Q8 arithmetic shifts. Removal subtracts the stored integer. `EntireCity` defaults to true and removal writes the opposite flag. Modifier argument resolution and delivery remain external. The tests use the existing placement and off-map managers and verify no gameplay RNG draws for ordinary travel or guard assignment. Exceptional placement and return creation still require host services.

## Gain Sources and Listening Post

* Both active handlers check unit type, unit and target locations, city status, idle espionage state, foreign ownership, alliance, minor civilization level, city center contamination and another matching mission at that location. Gain Sources also rejects positive remaining source turns. The shared versions omit the idle, minor and duplicate checks. A null unit preview succeeds. A missing unit definition bypasses the spy flag. Invalid target pointers or missing required city records fail closed where XP2 assumes valid pointers.
* The per-unit duration scan at `0x2c16475` skips **equal** operation indices. It returns the first different row's amount, or zero. Add the cultural dominance adjustment, then apply a positive total reduction to base turns using signed whole division by 100. Speed scaling follows. There is no minimum duration.
* Starting stores the resolved operation index and absolute end turn. Both missions refresh diplomatic visibility before reporting the start with the operation hash. Update finishes unit moves. CheckComplete leaves the queue active. The turn-start pass owns the deadline.
* Gain Sources waits if the owning city is missing. An alliance aborts the mission even before the deadline. Abort jumps to the center, wakes and resets the unit, sends two reports and requests notification. A due success wakes first, appends a source record, requests notification by location and clears the operation and end turn. The new record lasts the base turns times the duration multiplier scaled once for speed. Ordinary queue deactivation returns the unit to the center again and clears the remaining mission data.
* Listening Post grants visibility from the first eligible spy with this operation at the front of its queue. An expired post requests notification by unit, clears the operation and end turn, removes the front directly, resets, wakes, refreshes visibility and records result 5. Without a city, resolution only wakes and clears the operation and end turn. The separate deactivation path also removes the front directly before rechecking visibility for valid players.
* At `0x2da1960`, a true turn-start result still requests a manager pop. After a successful Listening Post this can remove the next queued order. During cancellation the handler's raw pop can leave an empty queue before `Manager::DeleteNode`. Native removal at `0x2da3170` matches a slot address. An empty queue has no matching slot, and the manager still clears the path cache. Direct tests cover empty and shifted slots.
* History stores the operation index, name index, target owner and city, city plot index, turn, result, level and the final integer argument. Results 2 and 4 defer reporting. Escape updates search backward for the latest name, operation, owner and city match, set the escape result and retain the higher level. District missions use the last integer for the gold amount, first technology index or Great Work list index.

The tests check unchanged gameplay RNG seed and call count for these missions. There are no direct gameplay RNG calls in these paths. Host subscribers can have additional effects. Supply movement and ordinary placement services, district and fallout state, loaded definitions, and an optional override for lost-city removal. Notification delivery and event subscribers remain external. City names and localized text are excluded.

## XP1 city missions

Register `xp1::SpyFabricateScandal`, `xp1::SpyFomentUnrest` and `xp1::SpyNeutralizeGovernor` before binding the registry. Populate `Types::missions` with the probability columns, `World::city_rules` with the seven signed whole global parameters, and the same spy, counterspy, notification and placement state as for [district missions](#district-missions). The `CityMissionFixture` uses synthetic parameter values. Zero-initialized fields do not indicate stock values.

Each order needs a deployed idle spy, a foreign city plot and no matching mission there from the same player. These checks apply to visibility previews too. Start sets the operation and deadline, refreshes visibility and reports. Update finishes moves. CheckComplete keeps the order active. None of the three turn-start handlers rechecks alliances or contamination. Losing the owning city at resolution wakes the spy and clears the operation and deadline without rolling.

The XP2 dispatch tables at `0x2f99170`, `0x2f99380` and `0x2f99750` use the [six shared outcomes](#outcomes-and-evidence) with the capture exception below. Both successes apply the effect, signal and grant experience. Undetected spies jump to the center before promotion, then reset and wake. The acting player receives a unit notification before affected players receive location notifications. Detected spies begin escape after these requests. History uses the entry plot and −1 for the extra value.

### Fabricate Scandal

Bind `World::envoys` to the game's [envoy orders](envoy_orders.md), supply the ordered living major IDs in the initializer and bind their [governor managers](governors.md) through `World::governors`. Keep both rosters and all sites current. The target must be a minor civilization with positive rival nonvirtual envoys. If the rival nonvirtual count falls to zero, the next activation aborts the order immediately. At `0x2dbb4dc` a capture roll on a minor city plot becomes a death, including in history. No second roll occurs.

At `0x2dbb688` and `0x2dbb973` the first virtual call removes rival major governors from this city without adding neutralization turns. The next removes rival envoys. Only players in this second result receive the loss notification. The budget is the base amount plus the spy's level times the per-level amount. XP2 compares this against effective rival tokens, including virtual tokens, and applies negative changes to raw tokens. If the budget covers the total, each positive rival holding is removed in living major order.

Otherwise `DistributeEnvoyRemoval` at `0x2dbc1b0` records each rival's effective total before allocating losses. Reduce a sole leader toward the runner-up. Remove one from every tied leader when the remaining budget permits. For a partial tie, put the first maximum **last** in the draw pool, sample with the gameplay RNG once per remaining removal and erase the chosen entry in order. Apply the accumulated changes in the original roster order. The implementation requires unique live player IDs and rejects a positive remaining budget with no positive holdings. The native loop assumes consistent rosters and totals.

### Foment Unrest

This order excludes allied and minor targets and permits fallout. Only the deadline gates resolution. Bind the city world's [identity context](identity.md). At `0x2dbdca0`, compute each change as its signed base plus the current level times its signed increment, then convert each to Q8. Change loyalty first, including any transfer selection at zero. Change the spy owner's accumulated identity second. A Free City can accumulate that identity from a major player. An ordinary major city only changes loyalty.

### Neutralize Governor

This order excludes allied and minor targets. The target owner's governor manager must have a governor assigned to this city, and the center must be uncontaminated. Losing the assigned governor aborts even before the deadline. At `0x2dbf8f0`, scale the sum of the base duration and the spy's current level for game speed. A positive duration and editable governor trigger unassignment with removal reporting, then add the scaled duration to any existing neutralization turns. A nonpositive duration returns the assigned governor unchanged.

The registry archive covers metadata. The effects, ordered notifications, escape state, gameplay RNG and history rely on pinned XP2 disassembly and direct C++ tests. The caller supplies event subscribers, notification delivery and escape decisions. No running-engine comparison was made for these missions.

## Spy Zombify

The Zombies mode row in `DLC/portugal/data/portugal_units_mode.xml` supplies eight turns, the city center target, probability columns 15, 1, 3, 1 and the spawn chance property 50. Registration at `0x2d77f11` uses the spy world and loaded definition. When no separate spy turns or mission row is supplied, the timing, probability and target lookups read the operation definition directly. The 16-byte DWARF class derives from SpyBaseHandler. The simulator borrows the world through that base.

A deployed spy can target a foreign non-allied city, including a minor. Busy state, duplicates and fallout do not block this handler. Only the optional results path reads the actual district plot. Start uses the district mission sequence. Turn start waits for an owning city. An alliance abort at `0x2db68be` falls through to the deadline check, so a reset deadline can resolve immediately.

The six entries at `0x2f987d0` use the shared spy outcomes. A capture on a minor city becomes a death. Both successes spawn first, grant experience and request notifications by unit and then location. The undetected spy returns to the center before gaining experience, wakes and resets. The detected spy enters escape after notification. There is no generic success signal. Mission history retains the original plot and extra value −1.

The handler reads `SPY_OPERATION_CHANCE_TO_SPAWN_ZOMBIE` from the definition property map. A nonpositive value, missing `UNIT_MODE_ZOMBIE` or empty living barbarian roster skips spawning. The handler snapshots all worked city plots in CityHexspace order, including the center when worked. Each plot draws once with bound 100 and spawns for a strictly lower roll. The first living barbarian initializes the unit at that plot. Formation validation uses 0x10 and INT32_MAX. Only result 2 moves it again with options 1 and validation 0. If both placement attempts fail, the created unit remains in its roster off-map.

The `zombify_*` checks use synthetic game state and the mode values above. They exercise all six outcomes, the minor exception, alliance fallthrough, history, notifications, placement and final gameplay RNG seeds. No live mode trace was compared.

## District missions

Register `xp1::SpyDisruptRocketry`, `xp1::SpyGreatWorkHeist`, `xp1::SpyRecruitPartisans`, `xp1::SpySabotageProduction`, `xp1::SpySiphonFunds` and `xp1::SpyStealTechBoost` before binding the operation contexts. Populate `Types::missions` with the resolved district index and probability columns for each operation hash. Provide the maximum spy level, source bonus, both player espionage records and live unit records for each spy. The `DistrictFixture` in the [tests](../tests/GameCore/Unit/Espionage.cpp) illustrates a complete setup with synthetic rules.

The shared handlers require a deployed spy and a foreign, non-allied city. A null actor fails. XP1 also rejects an active mission and minor targets. With a target output map, each valid district writes its plot index under native key `0x7341ab55`, modeled by `World::target_plots`. XP1 rejects duplicate operations at that district. Disrupt Rocketry, Recruit Partisans and Siphon Funds only check duplicates when the output map is present, as seen at `0x2dbad30`, `0x2dbfc85` and `0x2dc0fa5`. District lookup accepts replacements, and fallout uses the owner's buildable district type.

Start stores the operation index and deadline, jumps to the district, finishes movement, refreshes visibility and sends the start report. Update finishes moves again and CheckComplete leaves the order queued. Unit activation normally waits if the city is missing and aborts on alliance. Disrupt Rocketry and Recruit Partisans have exceptions described below. Once due, resolution records the plot occupied at resolution entry, the outcome, and the spy's level plus one when promotion is pending. Manager deactivation normally jumps to the center and clears mission state again. A spy awaiting escape keeps the district position, operation index and any carried loot, with a zero deadline. The caller supplies a route for [escape resolution](#escape-resolution).

### Mission effects

* **Siphon Funds** binds each target to the same `GameCore::City::Gold` account used for [tax](treasury.md). Before a positive deadline is due, take the floored city gold yield plus one, multiply by the current mission duration and add the spy’s signed balance. If the sum reaches two, subtract it from that balance. This keeps a negative amount and raises its magnitude only when the potential gain has increased by at least two. A nonpositive deadline still performs this check. A due turn skips the calculation. Success credits the spy owner’s treasury in Q8 and leaves a whole-gold debt on the city. Detected success flips the spy's balance positive and waits for escape before payment.
* **Steal Tech Boost** needs unfinished research. Visibility previews stop there. XP1 checks for a district even when unfinished and writes the district output before testing for a stealable technology. The shared handler requires a completed district. Both prefer the last eligible critical technology, then the last ordinary one. The shared selector iterates definition order. XP1 calls the [relations selector](relations.md) in initialized graph order. Bind `relations.technologies` and the two `relations.sources[].techs` to the graph and player records from starting grants. On success, reselect for each bonus and call [TriggerBoost](research.md) with source 4. Only the first technology goes into history. Detected success stores one technology on the spy without applying a boost.
* **Sabotage Production** requires a completed district with a pillageable building. The operation aborts if no eligible building remains, as Steal Tech Boost does if its last candidate disappears. Supply the same [damage rules](disaster_damage.md) as the target buildings. The handler repeatedly selects the most expensive eligible building and calls [SetPillaged](pillage.md) with no attacking player. This updates repair progress without damaging the district. Detected success still damages buildings and grants experience before escape. The implementation rejects an uneditable building that remains the first eligible candidate after pillaging.

### Disrupt Rocketry

Both handlers require a completed district and reject contamination. If any districts match the required type exactly, at least one must be intact. The turn-start check at `0x2daeab0` aborts on missing city, missing district reference, all targets pillaged or alliance. It skips the fallout recheck. Both successful outcomes call [district pillage](pillage.md) at the spy’s tile with actor and transfer set to −1. Buildings stay intact. The mission signal precedes promotion and notification. Undetected success returns to the center before promotion.

### Breach Dam

Bind the spy world through `Registry::RegisterAvailable` or register `xp2::SpyBreachDam` individually. Supply the dam district reference and probability columns. The XP2 catalog cited in [eras](eras.md) has eight base turns and probability columns 15, 1, 3 and 1. The tests use a three-turn synthetic mission to exercise the same six outcome seeds as the other district missions.

At `0x2dc8df0` admission requires a foreign, non-allied city and the first matching district, including replacements. That district must be complete, intact and free of contamination. The same check applies to previews. This handler permits minor cities, active mission state and duplicate targets. The optional output contains one plot index. At each turn start, check the dam again before the deadline. Contamination or damage aborts immediately. A new alliance leaves the order in progress. Missing city records fail the dam check where XP2 presumes a valid pointer.

At `0x2dc9c00` both successes first pillage the district at the spy's location with actor and transfer −1. Then look up the spy's current plot again and damage structures along **each** associated river. Bind `World::damage` to the [disaster damage manager](disaster_damage.md), its live districts and its event manager's [river model](map_turn.md). Overlapping floodplains can repeat damage to the same plot, including the dam. This path consumes no additional gameplay draw and leaves flood history and fertility alone.

The success signal follows damage. The undetected spy jumps to the center before gaining experience, resetting and waking. The detected spy gains experience on the dam and starts escaping after notification. The spy owner receives a unit notification and the defender receives the spy's location at notification time. The jump table at `0x2f9ab60` confirms the four failure paths shared with the other missions. History retains the original plot and −1 for the extra value.

### Great Work Heist

Bind `World::culture` to both [relics players](relics.md) with a common game list and stable city identities. The shared preview stops after the alliance check. XP1 also requires an idle spy and a district. It rejects contaminated districts, duplicate missions and minor targets. Execution writes the target plot before checking for a completed district and an eligible work.

At `0x2db1070` scan buildings on the district plot in definition order and then their slots in ascending order. The first work with a compatible vacancy in any of the spy owner’s cities wins. The turn-start check reselects and aborts if the last candidate disappears. Success reselects at the spy’s actual location. Result 4 stores the list index on the escaping spy, leaving the original slot occupied. Result 5 clears the first matching source slot and calls the recipient’s `AddGreatWork` before signaling, leaving creator data intact. Without a candidate at resolution, result 5 still returns and grants experience. Both successes use the selected list index in history, or −1 if absent.

### Recruit Partisans

Recruitment requires a completed district, no contamination and no pillaged district of the exact target type in the city. A district’s city ID comes from its plot. At `0x2db2148` and `0x2db2178`, an alliance and an ineligible district can each abort the mission. Both paths continue to the deadline check. Since abort sets the deadline to zero and jumps to the center, XP1 can roll and apply effects there in the same activation. The shared resolver at `0x2db22f0` simply returns.

The active XP1 resolver at `0x2dbfda0` starts with rebellion level two, subtracts one for the original owner and adds one if loyalty is strictly below half the maximum. Divide the integer maximum before converting to Q8. Supply the city world’s identity context for a custom maximum. The default is 100. Both successes spawn rebels first, then pillage buildings in descending cost order and damage the district. A detected spy still gains experience.

Supply `World::rebellion_tags` in definition order, the target owner’s external unit type choices via `partisan_type`, and the same damage and unit lifetime managers as the live city. At `0x2877900` each matching row requests one choice per creation attempt. The excluded tags include the row’s optional forbidden tag followed by the major-civilization-only tag. A choice of −1 skips the attempt. The first living barbarian player receives the unit through [StartingGrants](starting_grants.md). After initialization, search within four hexes for an alternate position with flag 32. A successful relocation finishes moves and signals. Failure calls [immediate removal](unit_lifetime.md). This path relies on the existing partial placement rules and supplied plot queries. The checks include an empty barbarian list, radius-four placement, removal after a failed search and successful damage after an abort.

### Outcomes and evidence

`ComputeNeededDieRoll` at `0x2be9530` adjusts the operation's base roll for levels, mission bonuses, sources, global modifiers, spies on home territory, a counterspy, nearby intact completed districts and city defense. Bind the [live defense modifiers](#modifiers-and-player-events). The first deployed defender with Counterspy at the front of its queue qualifies within one hex, or farther away with whole-city coverage in the same city. Supply that operation's registry entry and queue, with `World::manager` resolving the defender when rewarded. The [Counterspy](#counterspy) handler can populate that queue from a coordinate order.

For a probability query, `GetResultProbability` maps an operation index through the handler registry. Gain Sources and Listening Post return Q8 one only for result 5. The ten offensive operations and Zombify divide the requested result weight by 216 in single precision and truncate to Q8. Other handlers return Q8 one for any result. No draw occurs. The table dispatch at `0x2be6620` accepts Zombify.

XP2 builds six weights from the 216 possible totals of three six-sided dice. For a required roll of 12, the weights are 4, 16, 36, 25, 54 and 81. One gameplay RNG call selects a weighted result in ascending order. Additional draws can occur during promotion selection or inside subscribers. The tests exercise all six outcomes and check exact seeds and call counts. The branch assignments follow the pinned XP2 jump tables at `0x2f97b30`, `0x2f97e30`, `0x2f981e0`, `0x2f983a0`, `0x2f98550` and `0x2f99940`.

| Result | Effects |
|---:|---|
| 0 | Award counter yields, request delayed destruction, report death and reward a counterspy if present. |
| 1 | Award counter yields, append to the defender's captivity list, move the spy off map indefinitely and reward a counterspy if present. |
| 2 | Sleep and request escape decisions without new loot. |
| 3 | Reset at the city center and notify the spy owner of failure. |
| 4 | Apply the mission's detected success effects, sleep and request escape decisions. |
| 5 | Apply immediate success, return to the center, grant experience below the level cap and reset. |

For results 0 and 1, the defender's per-level award sums matching amount/divisor rows in Q8, skipping nonpositive divisors. Scale positive awards for speed and multiply by the attacking spy's level. Load the yield definitions in collection order. At peace the defender also records a turn under promise type `0xc298a89c` before signaling. The defending player’s [diplomacy component](diplomacy_actions.md) owns these records, keyed by foreign player and promise type. Bind `World::captivity` to [elimination](elimination.md) and the attacker's off-map callbacks to delayed removal. Keep the unit alive through reporting. An assisting counterspy returns to the center, earns experience, loses its front order and records its own success.

These checks compare registry metadata with an archive. Outcome, modifier, notification, production, research, treasury and RNG tests use constructed inputs. Localized strings, observer text events and external subscribers are excluded. The tests do not establish gameplay parity against a running engine.

## Modifiers and player events

The [additional function records](functions/spy_modifiers.tsv) cover the player, unit, effects, and escape functions. They use the pinned XP2 module and synthetic [direct tests](../tests/GameCore/Unit/Espionage.cpp). The Linux operation registry archive identifies the mission types. It provides no outcome trace for these additions.

Supply resolved argument values, with yield types as collection indices and numeric amounts in signed Q8. XP2 converts numeric arguments by shifting right eight bits, so −1 in raw Q8 produces −1 whole. The player offense flag and unit offensive flag default to true. The promotion defense flag defaults to false. Two effects read the unit operation definitions without using a returned row, which assumes initialized definitions.

* Bind `PlayerUnitProduction::espionage` for the same player's capacity and off-map count. Grant Spy skips nonmajor players on application. Removal still calls the capacity change, which sets nonmajor capacity to zero. A major's capacity changes by signed addition without a floor.
* Set `GameCore::Definition::UnitOperation::offensive` from the operation row. The offensive time effect visits every flagged operation in collection order. Operation chance rows accumulate on the first matching operation and side. Subtraction visits every matching row and drops zero results. The full unit reset clears both lists, the mission, route, loot and promotion counters. The ordinary end-of-mission reset preserves the modifiers.
* Supply `World::districts` in player district order. Roll calculation reads the current city and district defense values directly. Player global modifiers and the promotion effects of spies stationed at home contribute separately.
* At `0x2af3090`, removing a counterspy award deletes the first row matching **any** of yield, amount or divisor. The three equality branches converge at `0x2af3146`. Target city yield adjustments keep their row when the percentage reaches zero. On a matching success signal, each row reads the live city's yield and applies the signed percentage with a 64-bit intermediate and division toward zero. [GrantYield](starting_grants.md) receives the resulting Q8 amount without speed scaling.
* The emergency effect at `0x23aeac0` resolves its owner through the [diplomatic collection](diplomatic_collections.md) interface. It examines layer 2 at the city center and calls `CaptureSpy` for each valid unit of the target player, despite its name. Missing emergency interfaces fail, missing emergency instances succeed, and removal returns false. Keep the roster stable during delayed removal.

## Escape resolution

Set the externally chosen escape district with `SetEscapeRoute` and call `World::ResolveEscape` for a pending spy. Supply the current turn through the operation context, the four signed global parameters in `World::escape_rules`, district travel times in definition order, and the spy owner's capital and delayed removal bindings. The operation command that selects a route remains external.

1. An absent plot stops resolution without clearing the escape flag or drawing. Otherwise the flag clears before police placement. XP2 finds the longest positive travel time across all district definitions. Each completed local district with positive time has weight one plus this maximum minus its travel time. No city or no positive maximum skips the draw. A positive maximum with an empty local pool still draws with bound zero and selects index zero, following `0x2bea460` and `0x2704cc0`.
2. Subtract the escape boost and the level above one times its modifier from the base threshold. Also subtract the signed police modifier for a correct choice. The preview accepts a counterspy level modifier. Resolution passes a null counterspy. The six weights are the counts of three-die totals below the threshold minus two, the next two totals, the threshold and above, then three zeros. A threshold of 12 gives 81, 54, 81, 0, 0, 0. Selection consumes one gameplay draw even with a single positive weight. Use rules giving in-range dice table lookups. XP2 has no clamp here.
3. Death and capture pay counter yields first. Capture at a minor player's city center becomes death. Success applies the first available loot in the order positive gold, stolen technology, Great Work. Only a loot award dispatches the corresponding detected success and attempts promotion. Send notices to the spy owner and the target city's owner. Schedule a return to the capital using the district's unscaled travel time. If no capital exists, request delayed destruction.
4. Wake the spy, update the matching mission history including pending promotion, then clear its operation index. Keep the spy and city alive until these updates complete. Localized text and notification delivery remain external.

The `escape_resolution` test starts with seed 2 and a detected Steal Tech Boost. The mission draw, police draw and escape draw leave seed 2818548041 after three calls. These are checks of reconstructed state and RNG against the statically traced operations. No original engine replay was run.
