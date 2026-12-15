# Unit ranged attacks

[Function records](functions/ranged_operations.tsv) link Linux XP2 entries to [combat checks](../tests/GameCore/Combat/Ranged.cpp) and [effect checks](../tests/GameEffects/Effects/Ranged.cpp). This path covers a unit initiating ranged or bombard combat against another unit or a defensible district. The [air order](air_operations.md) shares the dispatcher and uses separate support, generation and resolution paths. City strikes have a different attacker.

## Binding an order

Call `RangeAttack::Register(registry, world)` after initializing the unit operation registry with the loaded definitions. Bind the registry to each participating operation context. The registry resolves hash `0x09d0292a` to a runtime slot and creates `SingleLocation` parameters. The ordinary queue can execute the request.

The host binds each movement unit to an `Actor` referencing its operation manager, maintenance and experience state. Placement supplies the map, occupants, diplomatic relations and defender selection. District bindings expose the live garrison and outer defense damage counters. Keep these objects alive until resolution completes, including on delayed death. Supply the loaded unit strengths, formation classes, abilities, sight, placement and player state. Declaration permission and both banned-action tests are separate queries when the players are at peace.

## Targeting and execution

* `CanStart` checks formation, movement, embarkation, domain and attack strength before the visible-only return. With an explicit target it checks distance, player visibility, unit sight through range two and `TestRangedAttackInto`. Modifier **equal to** 16 additionally requires a combat occupant.
* With no target and no output map, eligibility succeeds after the stacking check. When output is requested, short ranges enumerate sight plots. Longer ranges enumerate visible rings starting at one. `Targets` represents the two arrays keyed by `0x7341ab55` and `0x257d8b5f`. Each candidate has a plot index and either `0x34fec04d` or zero. An empty enumeration leaves existing output untouched.
* `Update` repeats the attack test. A defensible enemy district takes priority. Otherwise the placement manager finds the best defender with flags 1 or 17 according to the attacker's ability to target air. A ranged and bombard strength tie falls back to combat type selection for the test. Execution uses ranged on ties.
* At `0x28cc5a0`, the operation-manager virtual call with argument -1 resolves to `SetAutomateType` (slot +0xc0), which can clear orders. The later calls during resolution use `Clear` (+0x70). This distinction follows the pinned library's relocations. The attacker also loses fortification and concealment and completes pending movement before resolution.

## Priority Target

Set `GameCore::XP2::Unit::Commands::Manager::worlds.ranged` before [command registration](unit_commands.md).
The handler in slot 37 shares the ranged world's units, placement, sight,
movement and reporting. Its hash is `0x940a6c81`. Use the manager's scalar
request path to supply coordinates. The typed `PriorityTarget::MakeRequest`
only sets the slot. The shared location factory works without a combat
binding. Validation and execution require that binding, and Start requires
a location payload.

Preview requires a formation, positive movement, the attack-after-moving
check, the embarked land check, bypass ability and positive ranged or
bombard strength. Air units can qualify. The two stock effects read
`Bypass` and `CanFight` respectively. They default to false, apply the
configured value and write its inverse on removal. Supply decoded arguments
and ability assignment. The flags live on the movement unit.

Full validation counts matching friendly units at the origin on the
attacker's layer. Explicit targets require distance within range, current
visibility and unit sight through range two. With no coordinates or output,
validation succeeds after the stack check. With output it visits visible
neighbors in map order, including the origin, applying unit sight through
range two and checking distance again. The same parallel arrays as Range
Attack record every candidate and whether an attack is legal. An empty
search leaves both keys untouched. Loaded ranges must be nonnegative.

The combat test rejects spent attacks and defensible enemy districts.
Defender selection uses flags `0x29`, adding `0x10` when air targets are
excluded. This can select a support unit behind an escort. A combat unit
fails even if selected. The test uses the shared combat type and target
rules. Execution selects the defender again and chooses bombard only for
strictly greater strength. It clears defender automation, attacker
fortification and attacker automation, completes pending movement and
resolves the hit. The attacker keeps concealment.

Start repeats the combat test. Even if it fails or the target disappears,
Start finishes the acting unit's movement before the local command report.
Rejection by the manager before Start leaves movement untouched.

The pinned XP2 command vtable at `0x3afd210`, dispatch inventory and
instructions for the [recorded addresses](functions/unit_commands.tsv)
supply this control flow. The stock ability names come from the base and
expansion unit ability data. Synthetic tests exercise message delivery,
target arrays, movement and a zero-strength support hit for 65 damage
without a gameplay draw. There is no live or archived Priority Target
comparison. The archived ranged orders below only cover Range Attack.

## Gameplay effects

Damage uses the existing [combat](combat.md) helpers. The caller can supply bonuses from active proposals and other effects. The stock strength penalty is 17 for land ranged against naval units, bombard against land units and non-naval ranged against districts without the exemption. Ordinary positive-strength unit hits consume one gameplay draw. There is no retaliation or advance. Experience uses the base strength ratio, a ceiling before applying the experience modifier, then another ceiling and a cap of ten. The level-two barbarian and Free Cities unit limit returns one early. Kill experience precedes the retreat check.

District attacks generate garrison damage then outer defense damage. Ordinary ranged attacks halve the wall roll unless exempt. Application updates walls first when present, then garrison. Damage and XP use the existing district, health and experience managers. Resolution decrements attacks, finishes formation movement after the last attack unless movement is allowed, and refreshes formation attributes. A surviving defender can receive a multiplayer notice. A lethal hit requests delayed death and takes the capture or defeat path.

The host supplies proposal effects, [retreat inputs](melee_operations.md#retreat-searches-and-forced-movement), capture, relic creation, joint-war awards, notifications, statistics and signal subscribers. The shared [melee and ranged resolver](melee_operations.md) also handles [victory awards and retreat placement](melee_operations.md#victory-bonuses-and-retreat) and can apply unit war weariness when diplomacy is bound. The host also supplies any special combat generator and resolver through `generate_icbm` and `resolve_icbm`. Presentation and final removal of dead units remain external.

## Shared combat dispatch

An unset type now triggers inference before generation. Air domain takes
priority, then a special payload, then the unit or district pairing. Bind
`World::strikes` and `District::strike` to the [city manager and its live
district](city_range_attack.md) for district attacks. The actor's experience
must point to the same starting unit as the city bindings. A null random
stream requests averages. A supplied stream receives the damage rolls.
The execution argument controls whether modifiers see a preview result.

The [result members](combat_results.md) store component IDs, locations,
damage, experience, strengths, eras and flags for all four slots.
After any attempted generation, even one returning false, inspect attacker,
defender, interceptor and anti-air in that order. A lethal hit against a
unit with a retreat rule sets its retreat flag before the search.
The city binding combines eligibility and search into one query. If a plot
is valid, the result leaves one hit point. XP stays fixed. The first other
valid member gets damage credit using the *updated* damage plus the same
correction again. This can be negative. The 16-bit stores and signed reads
at `0x28e05d0`, `0x28e05f0`, `0x2168330` and `0x28e15b0` determine the
width and sign in that pass.

Resolution reports visibility for the first three unit slots, then checks
local plot visibility for placement and sends the combat report. The unit
attacker alone spends formation movement and can request forced retreat.
Both unit and district attacks use the same weariness calculation. Melee
retains the district's original player after conquest. Other attacks use
the live district or plot owner. Only units qualify for allied territory
and loss adjustments. Supply current major flags on unit health and pass
the initialized game for district or plot owner queries. The world passes
it automatically. Sentry wake precedes statistics and the game signal.
The additional player signal requires both an attacking and defending unit.

These branches use the pinned XP2 disassembly, the Linux evidence files
`city-strike-source.json` and `ranged-combat-source.json`, and synthetic
checks. The archived unit orders below exercise ordinary ranged outcomes.

## District defenses

For strength and garrison queries see [district strength](combat.md#district-strength-and-diplomatic-bonuses).

Bind the district to its owning city through `CityWalls` and share that
record across the city's districts. Set the unit flags and class tables on
each `Actor`. Supply the promotion class hashes in collection order through
`World::promotion_classes` and the class on each unit type through
`PlayerPromotions::types`. The class tables on a unit use hash keys. The
player's permanent and religion counters use collection indices. An empty
permanent counter vector means all zero. A populated one needs an entry
for every class.

An attacker's player must already be at war with the district owner for
adjacent effects. The scan visits the six directions in order and reads
`sight.units.occupants` by layer index, then by stored component order.
Keep that container synchronized with placement. Missing, delayed and
foreign units are skipped. The first matching unit ends the search. An
adjacent attacker can supply the effect itself. Bypass and full melee
damage have separate flags and separate class tables.

`World::GetDefenseType` selects the garrison when wall damage equals its
maximum or the bypass scan succeeds. Damage separately checks prevention.
A nonzero urban value from player buildings or the Free Cities record at
the owning city suppresses both adjacent effects. Positive city counters
can suppress either effect independently. A permanent player class grant
still gives full melee damage. The general or class-specific religion
grant also gives full melee damage when the attacker's founded religion
equals the city's current majority, including two absent religions.
Bind `World::religions` for those grants. The game effect producers that
populate the counters remain external.

The Linux evidence files `city-melee-generation-leaves.json`,
`city-melee-resolve-leaves.json` and `city-melee-walls-source.json` identify
the bypass scan and damage path. The pinned XP2 instructions at
`0x2bd9260`, `0x2be1ed0` and `0x2bd8f4f` through `0x2bd90eb` confirm the
second predicate, player allowances and integer percentage selection.
The new effect combinations, visitation order and draw checks are
synthetic. The [archived melee cases](melee_operations.md#district-evidence)
exercise ordinary damage.

## Evidence

The starting references were the Linux evidence files `ranged-combat-source.json`, `ranged-combat-ghidra-annotation-plan.json`, `ranged-combat-native-41615.json` and `ranged-wounded-native-75317.json` under the local c6-re checkout. The function boundaries, branches, constants and call targets were checked against the pinned Linux XP2 library and stock gameplay parameters.

The tests reconstruct two archived orders from the frozen small-ranged cases `fea098b3` and `9ab912ed`. On a 44×26 map, Archer (0, 196610) at (18, 12) attacks Warrior (63, 65536) at (18, 13). The checks compare an FNV-1a fingerprint of the 40-byte command body excluding the message type, and both complete 18-byte gameplay RNG records. The runtime slot is 26. The draw with bound 12 yields zero and changes seed and call count from `0xb3d48262`, 601 to `0x0b018ff3`, 602.

| Case | Initial Warrior damage | Computed roll | Stored damage | Archer XP gained |
|---|---:|---:|---:|---:|
| 41615 | 0 | 29 | 29 | 3 |
| 75317 | 90 | 41 | 100 | 4 |

The archived fields include unit damage (offset 65), remaining movement (77), attacks (81), XP (2192), formation movement (20) and moved flag (33). The wounded roll before clamping comes from the damage calculation and supporting annotations. The archive stores the clamped result. Both orders exhaust Archer attacks and movement, leaving it on the original plot.

These are selected state comparisons using supplied setup and reconstructed queue execution. The wounded case checks the delayed-death request. It stops before the archived removal from the plot. Fortification, concealment and pending movement setup are synthetic. District and bombard attacks, rejection cases, retreat and effect ordering also use synthetic tests. No original-engine run was performed for this module.
