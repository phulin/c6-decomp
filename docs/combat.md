# Unit strength and melee damage

For queued attacks see [Move To melee](melee_operations.md). The operation
integrates unit damage, retaliation, XP, movement and delayed death.

The standalone entry point is `c6::combat::GenerateMeleeDamage`. It returns both
members' base strength and modifier in signed Q8, damage taken in this exchange,
and cumulative damage. The input units remain unchanged. A null random pointer
selects average damage. A supplied stream advances in damage-call order.

## Scope and dependencies

This covers the damage portion of non-air melee combat with a known attacker,
defender and target plot, using the stock global parameters. Each `MeleeUnit`
supplies the unit definition's combat value, relevant owner stats and effects,
and current unit state. Supply the trained maximum only when enabled by the
definition. The formation adjustment is the owner's resolved adjustment for
this formation and domain. The era is absent for an unknown player era.
`max_damage` is the resolved unit value including any dynamic override.

`MeleeContext` supplies the target plot defense query, improvements or building
values, river crossing toward the attacker, coastal status, and the resolved
units on adjacent plots across all layers. Include each valid, found unit
occurrence, including the attacker. The helpers filter owner and component ID.
The location used to test coastal land for base strength is assumed to be the
defender's plot. Set `pass_results_to_modifiers` to false for the native path
passing null results to both modifier functions. This choice is independent
of the damage RNG mode.

The caller supplies the remaining additive Q8 contributions in
`other_attack_q8` and `other_defense_q8`. These include territory, religion,
government, neighbors, diplomacy, espionage, cities, levies, alliances and
the relevant proposed combat strength adjustment. Zero means no contribution.
The implementation does not generate or discard proposals, resolve the map or
look up those effects. Attack legality, experience, capture, death, movement,
damage application and notifications are outside this calculation. Civilian
and support branches describe damage fields only. No other combat type is
inferred from melee.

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
| `0x2be20e0` | Default damage parameters start with zero strengths, HP and damage fields, no defense type, and Q8 one for power scaling. The average and bypass flags start clear. Setting the first suppresses the draw even with a live stream. |
| `0x2bd8b80`, `0x2bd8980` | CalculateUnitVsUnitDamage checks defender base first. Nonpositive base returns 65 without drawing. Otherwise each Q8 base and modifier sum feeds CalculateDamage, with no outer defenses, 100 HP, minimum one, scaling 0.04 converted to raw 10, base 24, dampener five and global extra bound 12. The inner zero-strength checks follow the draw. |
| `0x28cf960` | GenerateMeleeUnitVsUnitCombatResults bypasses both calls for civilian defenders. Damage to defender at `0x28cfc6d` precedes retaliation at `0x28cfcf9`. Embarked defenders unable to fight skip retaliation. Support receives 100 after the calls. If both would die, the lower overkill survives with one HP, with ties favoring the attacker. The comparison uses unit maxima from `0x2c27600`. The result stores rounded modifiers at `0x28cff78` onward, after using fractional values for damage. |

## Verification

`tests/combat.cpp` checks both directions of the recorded wrapper call in
`c6-re/evidence/linux/melee-damage-wrapper-60916.json`. The referenced
`damage.jsonl` has SHA-256
`82b6a7e56ac08b22779cffa57d94c4c7e164b6ee3bab766e6efac7f04f07e6e1`.
The two results are 6 and 100 with matching intermediate and final sync seeds
and call counts. The recorded inputs already contain the four Q8 operands.
The tests for calculating these operands, gating retaliation, allocating
overkill and composing melee damage are instruction-derived synthetic cases.
There was no live engine run or full melee result comparison. The separate
`tests/damage.py` archive replay checks the existing inner damage routine.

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

Forward the Kill callback to `unit_lifetime::Manager` for units owned by
the starting roster. The manager handles nearby formations, paired units,
siege and roster disposal. The standalone damage tests use a recording
callback. The separate lifetime tests apply lethal damage and delayed
cleanup to live roster entries with synthetic inputs.
