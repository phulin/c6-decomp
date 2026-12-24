# Unit ranged attacks

## Order parameters

The registry resolves hash `0x09d0292a` to a runtime slot and creates `SingleLocation` parameters. The ordinary queue can execute the request.

## Targeting and execution

* With an explicit target it checks distance, player visibility, unit sight through range two and `TestRangedAttackInto`. Modifier **equal to** 16 additionally requires a combat occupant.
* With no target and no output map, eligibility succeeds after the stacking check. When output is requested, short ranges enumerate sight plots. Longer ranges enumerate visible rings starting at one. `Targets` represents the two arrays keyed by `0x7341ab55` and `0x257d8b5f`. Each candidate has a plot index and either `0x34fec04d` or zero. An empty enumeration leaves existing output untouched.
* `Update` repeats the attack test. A defensible enemy district takes priority. Otherwise the placement manager finds the best defender with flags 1 or 17 according to the attacker's ability to target air. Execution uses ranged on ties.
* At `0x28cc5a0`, the operation-manager virtual call with argument -1 resolves to `SetAutomateType` (slot +0xc0), which can clear orders. The later calls during resolution use `Clear` (+0x70). This distinction follows the pinned library's relocations. The attacker also loses fortification and concealment and completes pending movement before resolution.

## Priority Target

Set `GameCore::XP2::Unit::Commands::Manager::worlds.ranged` before [command registration](unit_commands.md).
The handler in slot 37 shares the ranged world's units, placement, sight,
movement and reporting. Its hash is `0x940a6c81`. The typed `PriorityTarget::MakeRequest`
only sets the slot.

Preview requires a formation, positive movement, the attack-after-moving
check, the embarked land check, bypass ability and positive ranged or
bombard strength. Air units can qualify. The two stock effects read
`Bypass` and `CanFight` respectively. The flags live on the movement unit.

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
fails even if selected. Execution selects the defender again and chooses bombard only for
strictly greater strength. It clears defender automation, attacker
fortification and attacker automation, completes pending movement and
resolves the hit. The attacker keeps concealment.

Start repeats the combat test. Even if it fails or the target disappears,
Start finishes the acting unit's movement before the local command report.
Rejection by the manager before Start leaves movement untouched.

The pinned XP2 command vtable at `0x3afd210`, dispatch inventory and
instructions for the [recorded addresses](functions/unit_commands.tsv)
supply this control flow. The stock ability names come from the base and
expansion unit ability data. The archived ranged orders below only cover Range Attack.

## Gameplay effects

Damage uses the existing [combat](combat.md) helpers. The stock strength penalty is 17 for land ranged against naval units, bombard against land units and non-naval ranged against districts without the exemption. Ordinary positive-strength unit hits consume one gameplay draw. There is no retaliation or advance. Experience uses the base strength ratio, a ceiling before applying the experience modifier, then another ceiling and a cap of ten. The level-two barbarian and Free Cities unit limit returns one early. Kill experience precedes the retreat check.

District attacks generate garrison damage then outer defense damage. Ordinary ranged attacks halve the wall roll unless exempt. Application updates walls first when present, then garrison. Damage and XP use the existing district, health and experience managers. Resolution decrements attacks, finishes formation movement after the last attack unless movement is allowed, and refreshes formation attributes. A surviving defender can receive a multiplayer notice. A lethal hit requests delayed death and takes the capture or defeat path.

## Shared combat dispatch

An unset type now triggers inference before generation. Air domain takes
priority, then a special payload, then the unit or district pairing. A null random
stream requests averages.
The execution argument controls whether modifiers see a preview result.

The [result members](combat_results.md) store component IDs, locations,
damage, experience, strengths, eras and flags for all four slots.
After any attempted generation, even one returning false, inspect attacker,
defender, interceptor and anti-air in that order. A lethal hit against a
unit with a retreat rule sets its retreat flag before the search. If a plot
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
and loss adjustments. The world passes
it automatically. Sentry wake precedes statistics and the game signal.
The additional player signal requires both an attacking and defending unit.

## District defenses

For strength and garrison queries see [district strength](combat.md#district-strength-and-diplomatic-bonuses).

An attacker's player must already be at war with the district owner for
adjacent effects. The scan visits the six directions in order and reads
`sight.units.occupants` by layer index, then by stored component order. Missing, delayed and
foreign units are skipped. The first matching unit ends the search. Bypass and full melee
damage have separate flags and separate class tables.

`World::GetDefenseType` selects the garrison when wall damage equals its
maximum or the bypass scan succeeds. Damage separately checks prevention.
A nonzero urban value from player buildings or the Free Cities record at
the owning city suppresses both adjacent effects. Positive city counters
can suppress either effect independently. A permanent player class grant
still gives full melee damage. The general or class-specific religion
grant also gives full melee damage when the attacker's founded religion
equals the city's current majority, including two absent religions.

The Linux evidence files `city-melee-generation-leaves.json`,
`city-melee-resolve-leaves.json` and `city-melee-walls-source.json` identify
the bypass scan and damage path. The pinned XP2 instructions at
`0x2bd9260`, `0x2be1ed0` and `0x2bd8f4f` through `0x2bd90eb` confirm the
second predicate, player allowances and integer percentage selection. The [archived melee cases](melee_operations.md#district-evidence)
exercise ordinary damage.

## Evidence

The starting references were the Linux evidence files `ranged-combat-source.json`, `ranged-combat-ghidra-annotation-plan.json`, `ranged-combat-native-41615.json` and `ranged-wounded-native-75317.json` under the local c6-re checkout. The function boundaries, branches, constants and call targets were checked against the pinned Linux XP2 library and stock gameplay parameters.

The draw with bound 12 yields zero and changes seed and call count from `0xb3d48262`, 601 to `0x0b018ff3`, 602.

| Case | Initial Warrior damage | Computed roll | Stored damage | Archer XP gained |
|---|---:|---:|---:|---:|
| 41615 | 0 | 29 | 29 | 3 |
| 75317 | 90 | 41 | 100 | 4 |

The archived fields include unit damage (offset 65), remaining movement (77), attacks (81), XP (2192), formation movement (20) and moved flag (33). The wounded roll before clamping comes from the damage calculation and supporting annotations. The archive stores the clamped result. Both orders exhaust Archer attacks and movement, leaving it on the original plot.

The wounded case checks the delayed-death request. It stops before the archived removal from the plot.
