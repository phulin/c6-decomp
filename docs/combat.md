# Unit strength and melee damage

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
| `0x2bd8b80`, `0x2be20e0`, `0x2bd8980` | CalculateUnitVsUnitDamage checks defender base first. Nonpositive base returns 65 without drawing. Otherwise each Q8 base and modifier sum feeds CalculateDamage, with no outer defenses, 100 HP, minimum one, scaling 0.04 converted to raw 10, base 24, dampener five and global extra bound 12. The inner zero-strength checks follow the draw. |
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
