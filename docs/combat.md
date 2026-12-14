# Unit strength and melee damage

For queued attacks see [Move To melee](melee_operations.md). The operation
integrates unit damage, retaliation, XP, movement and delayed death.

The standalone entry point is `Simulation::Combat::GenerateMeleeDamage`. It calculates
the exchange without applying damage to the input units. A null random pointer
selects average damage. A supplied stream advances in damage-call order. The
result includes cumulative damage, maximum HP, XP, advance and retaliation
flags. The returned strength fields use Q8. Modifiers are rounded to whole
points after both rolls.

## Scope and dependencies

For direct attack and defense queries set `MeleeContext::type` and each
`MeleeUnit::domain` using the loaded domain index. The default type is melee.
An unspecified domain falls back to sea for a naval unit and land otherwise.
Supply the unit's combat value, owner stats, eligible trained maximum, formation
adjustment for this domain and rank, and current era if known. `max_damage`
includes any dynamic override. The wounded and support formulas still use
the global 100 HP denominator.

Supply plot presence, physical defense, improvement or building defenses,
river crossing toward the attacker, and coastal status. The base strength and
landing queries share one coastal value for the usual attack on the defender's
plot. Religious terrain takes the whole point result of
`ReligiousCombat::GetReligiousTerrainBonus`. For air defense supply the
target's owning city player and city anti-air modifier if a city resolves.
Set `pass_results_to_modifiers` to false for the native path passing null
results to both strength functions, independently of the RNG mode.

Bind `MeleeContext::world` to a `CombatMap` with the map, unit container,
player rosters and source, defender and target locations. Adjacency queries
visit each direction and layer in order. They resolve valid component IDs
with the player's low-word slot lookup. Supply current mover combat values,
activity and domain, plus the roster's damage, anti-air value and levy flag.
Without this binding, provide the resolved occurrences in
`adjacent_to_attacker` and `adjacent_to_defender`. The latter also supplies
the target neighborhood for air support in this mode.

Use `MeleeContext::bonus` for the remaining territory, religion, government,
diplomacy, espionage and city queries. The rules call these in native order
on the applicable branch. The [unit modifiers](unit_modifiers.md) include
helpers for holy sites, neighbors and enacted military policies. A bound
hook also supplies the neighbor bonus, which otherwise uses the map or
resolved adjacent units. Existing operation callers can still supply
additive Q8 totals in `other_attack_q8` and `other_defense_q8`. Include each
contribution once. The separate ranged and religious operation wrappers
already resolve some of these effects and combat type penalties themselves.

## Proposals and promotions

`GameEffects/ProposedCombat.hpp` declares the proposal manager and the two unit
percentage effects. Bound proposal subscribers can inspect the same
`ProposedCombat` participant view used by the healing requirement leaves.
The manager owns a copy, publishes it after insertion and unlinks it before
calling the object destruction handler. Keep unit and plot references alive
until destruction. Supply the active ID for direct modifier queries.

The [collection records](functions/combat_collections.tsv) cover the temporary
proposal wrapper, player and unit event dispatch, and player, unit, alliance
and emergency collections. Pass a modifier system to the proposal manager to
query active effects and notify the system of subject destruction. A proposal
has a signed instance ID for object ordering. Its manager supplies a unique
serial number that must remain stable until removal.

The manager dispatches the two player keys before the two unit keys. It
skips invalid and duplicate keys on each pass. An individual owner uses the
keyed event. Alliance and emergency collections filter the general event.
District participants contribute their owner IDs to player matching. The
host supplies resolved district owners and keeps them valid throughout each
proposal. Clearing the manager detaches the whole current collection before
the first destruction callback. New proposals created by those callbacks
remain active.

Synthetic tests cover all seven participant combinations, key filtering,
reentrant clearing and an attached modifier changing a live proposal. The
comparison uses pinned Linux XP2 disassembly. No engine comparison was run.

`GenerateMeleeDamage` creates its own melee proposal when a manager is
bound, skips it for civilians and forgets it after overkill resolution.
The manager stores capture permissions and post-combat yield lists for
effect subscribers. This calculation does not perform captures or grant
yields. The capture chance branch at `0x28cfd59` only formats preview text.
The XP callback runs for the defender then the attacker. Both receive the
same kill flag from cumulative defender damage against 100. Bind the
defender count to determine advancement. An unbound callback gives zero
XP or assumes fewer than two defenders. The queued operation has its own
XP and defender count bindings. Attack legality, resolution, death,
movement and notification dispatch remain separate.

## District strength and diplomatic bonuses

The [strength records](functions/combat_strength.tsv) cover standalone
queries and the live district path. Bind `MeleeContext::rules` to read
diplomatic combat effects and reciprocal visibility from the same live
`GameCore::Player::Diplomacy`. Supply the event turns for each diplomatic source
and refresh `StrengthRules::turn` with the game. Sources 1 through 6 and
8 qualify when the event turn is positive. The final turn is inclusive.
Only a religious combat type selects the religious rows. Both players
must be major for the visibility bonus. The unit's per-level amount uses
its full visibility and its higher-visibility amount applies to a positive
difference. Without this binding the two queries use the bonus hook.

For live district defense, bind `Simulation::RangedOperations::District::strike` and
attach `DistrictStrength` to the strike district. Keep the damage views
synchronized. Supply building outer strength and district city strength in
definition order, the live placement and unit lookup, and the most envoys
received if the player accepts influence. Initialize the city's district
list and player lookup. The rules use the original owner's training record
for Free Cities. They subtract ten from the trained maximum. The defender
lookup with flag 16 can replace that base with a stronger wounded unit.
Ordinary garrison queries use flags zero and check completion and internal
district status. Walls require a positive sum from owned buildings before
the outer city adjustment applies. Completed intact districts contribute
a positive combined sum. The stock envoy rate is one. The signed inner
city adjustment applies last.

The attack against a district skips unit flanking and the ordinary city
combat bonus. It still checks friendly city bonuses and positive district
bonuses on units without religious strength. The defense query always
uses garrison damage, including when outer defenses are targeted. Its
terrain and proposal adjustments are separate from the base modifiers.
Bind `World::proposals` to create one shared proposal for the pair. For a
standalone query pass the plot and a context with a proposal manager.
The standalone district defense overload takes the manager directly and
proposes combat with a null plot.

Evidence comes from the Linux `city-siege-strength-source.json`,
`city-ranged-source.json` and `city-melee-source.json` research, the
pinned XP2 instructions and stock global parameters. The diplomatic
source dispatch table at `0x2f59960` skips source 7. Combat rules
initialization clears one word whose meaning remains unknown. Manager
initialization only registers a log. Synthetic checks cover the new
calculations and proposal lifetimes. No original-engine comparison ran.

## Instruction evidence

RVAs refer to the supplied Linux XP2 library, SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
The binary's debug types identify formation class 1 as support, 2 as civilian,
and domain 1 as air. Stock values below come from
`Base/assets/gameplay/data/globalparameters.xml`.

| RVA | Observed behavior used here |
|---|---|
| `0x2c285d0`, `0x2c287a0` | GetCombat and GetEraStrengthModifier. Trained maximum precedes the embarked replacement. Only positive intrinsic modifiers add strength. Positive subtotals gate formation and then era. Corps add 10, armies 17, plus the owner adjustment from `0x2ba6ab0`. The era multiplier uses chronology index. |
| `0x2bda490` | GetStrengthReductionForDamage uses a negative multiplier as a request for the global 10. It first subtracts the Q8 reduction percentage times that multiplier, then multiplies by the Q8 damage percentage. Both percentages use binary32 multiplication by 0.01. |
| `0x1fceb70`, `0x1fceb20`, `0x1fe55e0`, `0x206f400` | Float conversion combines the floored whole part with a truncated fractional byte. Multiplication drops eight low product bits. Division truncates toward zero. Round adds bit 7 to the arithmetic shift by eight, including for negative inputs. |
| `0x2bde530`, `0x2bd99d0` | Attack and defense modifier paths subtract wounds using the global 100 HP denominator, then positive fuel reduction for major owners. Delayed death of either participant zeros attack modifiers. Defenseless support skips defense modifiers. Embarked defenders unable to fight return after penalties when passed a results object. |
| `0x2bda540`, `0x2bdb580`, `0x2bdc460`, `0x2bde0b0`, `0x2bde220` | Signed barbarian bonus, three per positive fortify turn, Q8 unused movement bonus, owned luxury attack bonus and eligible amphibious landing penalty of 10. |
| `0x2bdb060` | Physical terrain path starts with the plot virtual query at `0x2bdb12f`. An improvement precludes buildings even if pillaged. Positive intact improvement defense or positive building defenses add to the plot value. An unignored melee river crossing adds five. |
| `0x2bdda90`, `0x2bdb8d0` | Flanking and support require combat adjacency. Both count other owned combat units near the defender. Only flanking excludes air and embarked units. Each contributes two before multiplying the subtotal by a Q8 modifier divided by 100 and adding that product. |
| `0x2bdea84`, `0x2bdeb2d` | Bombard against land and land ranged against sea subtract the same stock 17. Religious combat selects its own flanking, terrain and support queries. |
| `0x2bda640`, `0x2bda970`, `0x2bdac80` | Air defenders receive support from other owned combat aircraft on Intercept. A non-air unit with positive anti-air facing an air attacker uses other owned positive anti-air units and its own city's bonus. Each supporting unit adds five times its remaining health fraction in Q8. Both paths skip the ordinary terrain, fortification and player bonuses. |
| `0x2bdc010`, `0x2bdc310` | Count other owned levied combat units around the participant and multiply by its modifier. Positive owner alliance count adds a separate signed product. |
| `0x2357770`–`0x2357810`, `0x235b870`–`0x235b910` | Flanking and support promotions convert Percent with an arithmetic shift. Apply adds it. Both removal paths use the zero comparison to add one for zero, otherwise zero. |
| `0x23ca480`, `0x23ca5d0`, `0x23ca8a0`, `0x23508b0` | Increment the proposal ID before dispatch. A player matching the attacker changes the attack subtotal. All others change defense. The strength queries read these signed whole point fields even without preview results. |
| `0x2be20e0` | Default damage parameters start with zero strengths, HP and damage fields, no defense type, and Q8 one for power scaling. The average and bypass flags start clear. Setting the first suppresses the draw even with a live stream. |
| `0x2bd8b80`, `0x2bd8980` | CalculateUnitVsUnitDamage checks defender base first. Nonpositive base returns 65 without drawing. Otherwise each Q8 base and modifier sum feeds CalculateDamage, with no outer defenses, 100 HP, minimum one, scaling 0.04 converted to raw 10, base 24, dampener five and global extra bound 12. The inner zero-strength checks follow the draw. |
| `0x28cf960` | GenerateMeleeUnitVsUnitCombatResults bypasses both calls for civilian defenders. Damage to defender at `0x28cfc6d` precedes retaliation at `0x28cfcf9`. Embarked defenders unable to fight skip retaliation. Support receives 100 after the calls. If both would die, the lower overkill survives with one HP, with ties favoring the attacker. The comparison uses unit maxima from `0x2c27600`. The result stores rounded modifiers at `0x28cff78` onward, after using fractional values for damage. |

## Verification

`tests/GameCore/Combat/Manager.cpp` checks both directions of the recorded wrapper call in
`c6-re/evidence/linux/melee-damage-wrapper-60916.json`. The referenced
`damage.jsonl` has SHA-256
`82b6a7e56ac08b22779cffa57d94c4c7e164b6ee3bab766e6efac7f04f07e6e1`.
The two results are 6 and 100 with matching intermediate and final sync seeds
and call counts. The recorded inputs already contain the four Q8 operands.
The tests for calculating these operands, gating retaliation, allocating
overkill and composing melee damage are instruction-derived synthetic cases.
So are the live roster, promotion, proposal lifetime and air support tests.
The separate `tests/damage.py` archive replay checks the inner damage routine.

The [focused live rules comparison](../tests/rules.py) calls the initialized
XP2 combat rules and compares 5,555 raw Q8 wound penalties across all integer
damage percentages from 0 through 100. Another 189 rows compare average
unit damage in both directions. They vary base and modified strength around
zero independently and probe fractional modifiers near whole points. For
example, a base of zero raised to 20 by modifiers takes 65 damage against a
strength of 20. Raising the base to one raw Q8 unit while keeping the same
total drops damage to 30. These probes exclude RNG and full melee results.

## Applying unit damage and healing

The functions below mutate one `MeleeUnit`. The caller still chooses which
results to apply and in what order. `GenerateMeleeDamage` remains a calculation.
For a dynamic maximum, assign `GetMaxDamage(converted_property)` to
`unit.max_damage`. Pass an empty optional for the stock cap. The caller
resolves the dynamic property and keeps the field current.

`HealthEffects` supplies the operation queue, reporting, signals and unit
manager. `HealOperationAtFront` means the queue is nonempty and its first
operation is Heal. `ClearOperations` requests a clear of the entire queue.
Queue mutation and event subscribers remain external. The [unit lifetime
manager](unit_lifetime.md) can handle destruction. Callbacks
must preserve the unit's lifetime through any subsequent work in that call.
The following addresses refer to the same Linux XP2 binary as above.

| RVA | Observed behavior |
|---|---|
| `0x2c27600`, `0x20a8dc0` | GetMaxDamage selects dynamic property `0x7d3fc711` if present, otherwise global 100. IsDead compares signed damage >= that threshold independently of the delayed death flag. |
| `0x2c27520`, `0x2d578c0`, `0x2702cd0` | SetDamage stores the input clamped to 0–100, even for a different unit maximum. A change sends event `0xf8a5ab14` with component ID, current, previous and unit maximum. It then checks the stored damage again. At zero it checks the front operation and may call Clear (`0x2da2710`), even after an unchanged write. |
| `0x2c27630` | Unit ChangeDamage adds in 32 bits before SetDamage. Neither instance function calls Kill or emits UnitHealed. This agrees with the earlier tribal village investigation in `c6-re/evidence/linux/tribal-village-source-resolved.txt` around line 600. |
| `0x26af2c0`, `0x26af300` | Manager ChangeDamage runs the instance change first and then requests Kill with delay and the supplied player whenever IsDead holds, even after a no-op or an earlier request. DoDelayedDeath checks only the delayed flag, requests immediate Kill with player -1 and returns true if set. |
| `0x2c27640`, `0x2c276c0` | ChangeTerritoryHealing and ChangeTerritoryHealingReligion update separate signed counters. Territory 0 changes all three, 1–3 select friendly, neutral or enemy and other values do nothing. Additions wrap (`0x2c2c2e0`–`0x2c2c350`). |
| `0x2bcc770` | CanAccessResourceForUnitHealing accepts a civilization level exemption or a signed sum of owned and imported amounts at least one. Supply the two GetResourceAmount results with final argument true. |
| `0x2bf4c10` | HealUnit skips a missing unit, ineligibility, delayed death or missing plot. A strategic resource requirement accepts either the access predicate or positive owned amount. The player's foreign prohibition blocks enemy territory, the neutral prohibition blocks neutral territory. |
| `0x2bf4d38`–`0x2bf50e3` | Naval uses 20/0/0 plus ordinary modifiers in friendly/neutral/enemy territory. Other units with positive religious strength take the larger of district rate and positive intact owned improvement rate, then religious territory and owned purchasing city extras. Remaining units use 15/10/5, with 20 in a friendly city. Embarkation suppresses ordinary neutral and enemy rates including modifiers. Only this last branch adds the owned purchasing city's established governor bonus. |
| `0x2bf5051` | A positive rate always calls instance ChangeDamage with its negative, then signals UnitHealed with the rate and the before-minus-after difference, even when zero HP was restored. Eligibility is unchanged. |

### Live healing inputs

Bind `HealingContext::world` to a `HealingWorld` with the map yield layers,
city roster, governor managers by player, the healing player's districts and
improvement definition rates. Keep `location` current with the unit and set
`has_plot` for a placed unit. The turn manager refreshes the placement flag
and eligibility. Supply diplomatic territory separately from ownership,
along with the definition and strategic resource inputs. A bound
`PlayerHealing` shares the player's current prohibitions with the unit and
its [orders](rest_repair.md). Without those bindings, isolated tests can
supply plot flags, district and improvement rates and local prohibitions.
City and governor bonuses require the live stores.

`GetPurchasedByCity` at `0x2a41fc0` checks the plot's owning city ID, then
uses the owner's city manager to find the slot. The working city is
irrelevant. HealUnit reads the purchasing city's religion at `0x2bf4f96`
or queries the city's owner's assigned governor at `0x2bf502b`. It checks
establishment before reading the governor's current bonus. The land branch
still performs this check when embarkation or unclassified territory left
the base rate at zero. Naval domain is independent of formation class.
Stock rates and the strategic minimum come from the base global parameters
XML.

### Healing effects and combat requirements

The [function records](functions/core.tsv) identify each effect and its
direct tests. Numeric arguments arrive in signed Q8 and convert by arithmetic
right shift. Both territory effects store the amount before checking the
exact Type string. Valid values are `ALL`, `FRIENDLY`, `NEUTRAL` and `ENEMY`.
Apply and Remove succeed even with a null subject. Governor establishment
and removal can attach and detach `AdjustExtraHealGovernor` through the
[governor manager](governors.md).

* `AdjustDisableHealing` writes one player flag. Foreign selects enemy
  territory, otherwise the effect selects neutral. Removal writes the
  inverse of Disable. Both arguments default to false.
* `AdjustUnitHeal` writes only on positive damage. It calls SetDamage
  directly, can clear a leading Heal order and returns false after the
  write. The [village](village.md) reward uses the same body. The
  post-combat effect instead changes the attack actor's cumulative bonus.
* `GrantHealAfterAction` toggles the movement permission read during action
  processing. Explicit removal clears it even though SupportsRemove returns
  false.
* `CombatQueries` registers two constant requirements. Bind the proposed
  combat and context player interfaces and the MinimumAmount argument.
  OpponentIsWounded requires the attacking player and a defender with
  positive damage. UnitDamageMinimum compares the defender's signed damage
  inclusively with the threshold. It rejects initialization when the
  proposal interface is absent. Both snapshot their result at initialization.

The supplied `c6-re/docs/linux-unit-healing.md` notes and the pinned XP2
disassembly support these branches. The tests use synthetic state, including
the live governor, city, district, operation and movement records. No
original-engine comparison ran for this path. The audited healing functions
make no direct RNG draw. Proposal generation, modifier argument resolution,
signal subscribers and any draws they perform remain caller responsibilities.

Forward the Kill callback to `GameCore::Unit::Manager` for units owned by
the starting roster. The manager handles nearby formations, paired units,
siege and roster disposal. The standalone damage tests use a recording
callback. The separate lifetime tests apply lethal damage and delayed
cleanup to live roster entries with synthetic inputs.
