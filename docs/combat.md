# Unit strength and melee damage

For queued attacks see [Move To melee](melee_operations.md). The operation
integrates unit damage, retaliation, XP, movement and delayed death.

A null random pointer
selects average damage. The returned strength fields use Q8. Modifiers are rounded to whole
points after both rolls.

## Dependencies

An unspecified domain falls back to sea for a naval unit and land otherwise. `max_damage`
includes any dynamic override.

The rules call these in native order
on the applicable branch. The [unit modifiers](unit_modifiers.md) include
helpers for holy sites, neighbors and enacted military policies. The separate ranged and religious operation wrappers
already resolve some of these effects and combat type penalties themselves.

## Proposals and promotions

`GameEffects/ProposedCombat.hpp` declares the proposal manager and the two unit
percentage effects. Bound proposal subscribers can inspect the same
`ProposedCombat` participant view used by the healing requirement leaves.
The manager owns a copy, publishes it after insertion and unlinks it before
calling the object destruction handler.

The [collection records](functions/combat_collections.tsv) cover the temporary
proposal wrapper, player and unit event dispatch, and player, unit, alliance
and emergency collections. A proposal
has a signed instance ID for object ordering.

The manager dispatches the two player keys before the two unit keys. It
skips invalid and duplicate keys on each pass. An individual owner uses the
keyed event. Alliance and emergency collections filter the general event.
District participants contribute their owner IDs to player matching. Clearing the manager detaches the whole current collection before
the first destruction callback. New proposals created by those callbacks
remain active.

The comparison uses pinned Linux XP2 disassembly.

The manager stores capture permissions and post-combat yield lists for
effect subscribers. This calculation does not perform captures or grant
yields. The capture chance branch at `0x28cfd59` only formats preview text.
The XP callback runs for the defender then the attacker. Both receive the
same kill flag from cumulative defender damage against 100. Attack legality, resolution, death,
movement and notification dispatch remain separate.

## District strength and diplomatic bonuses

Sources 1 through 6 and
8 qualify when the event turn is positive. The final turn is inclusive.
Only a religious combat type selects the religious rows. Both players
must be major for the visibility bonus. The unit's per-level amount uses
its full visibility and its higher-visibility amount applies to a positive
difference.

The rules use the original owner's training record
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

Evidence comes from the Linux `city-siege-strength-source.json`,
`city-ranged-source.json` and `city-melee-source.json` research, the
pinned XP2 instructions and stock global parameters. The diplomatic
source dispatch table at `0x2f59960` skips source 7. Combat rules
initialization clears one word whose meaning remains unknown. Manager
initialization only registers a log.

## Instruction evidence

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

## Evidence

The referenced
`damage.jsonl` has SHA-256
`82b6a7e56ac08b22779cffa57d94c4c7e164b6ee3bab766e6efac7f04f07e6e1`.
The two results are 6 and 100 with matching intermediate and final sync seeds
and call counts. The recorded inputs already contain the four Q8 operands.

## Applying unit damage and healing

The [unit lifetime
manager](unit_lifetime.md) can handle destruction. Callbacks
must preserve the unit's lifetime through any subsequent work in that call.
The following addresses refer to the same Linux XP2 binary as above.

| RVA | Observed behavior |
|---|---|
| `0x2c27600`, `0x20a8dc0` | GetMaxDamage selects dynamic property `0x7d3fc711` if present, otherwise global 100. IsDead compares signed damage >= that threshold independently of the delayed death flag. |
| `0x2c27520`, `0x2d578c0`, `0x2702cd0` | SetDamage stores the input clamped to 0–100, even for a different unit maximum. A change sends event `0xf8a5ab14` with component ID, current, previous and unit maximum. It then checks the stored damage again. At zero it checks the front operation and may call Clear (`0x2da2710`), even after an unchanged write. |
| `0x2c27630` | Unit ChangeDamage adds in 32 bits before SetDamage. Neither instance function calls Kill or emits UnitHealed. This agrees with the earlier tribal village investigation in `c6-re/evidence/linux/tribal-village-source-resolved.txt` around line 600. |
| `0x26af2c0`, `0x26af300` | DoDelayedDeath checks only the delayed flag, requests immediate Kill with player -1 and returns true if set. |
| `0x2c27640`, `0x2c276c0` | ChangeTerritoryHealing and ChangeTerritoryHealingReligion update separate signed counters. Territory 0 changes all three, 1–3 select friendly, neutral or enemy and other values do nothing. Additions wrap (`0x2c2c2e0`–`0x2c2c350`). |
| `0x2bcc770` | CanAccessResourceForUnitHealing accepts a civilization level exemption or a signed sum of owned and imported amounts at least one. |
| `0x2bf4c10` | HealUnit skips a missing unit, ineligibility, delayed death or missing plot. A strategic resource requirement accepts either the access predicate or positive owned amount. The player's foreign prohibition blocks enemy territory, the neutral prohibition blocks neutral territory. |
| `0x2bf4d38`–`0x2bf50e3` | Naval uses 20/0/0 plus ordinary modifiers in friendly/neutral/enemy territory. Other units with positive religious strength take the larger of district rate and positive intact owned improvement rate, then religious territory and owned purchasing city extras. Remaining units use 15/10/5, with 20 in a friendly city. Embarkation suppresses ordinary neutral and enemy rates including modifiers. Only this last branch adds the owned purchasing city's established governor bonus. |
| `0x2bf5051` | A positive rate always calls instance ChangeDamage with its negative, then signals UnitHealed with the rate and the before-minus-after difference, even when zero HP was restored. Eligibility is unchanged. |

### Live healing inputs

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

Numeric arguments arrive in signed Q8 and convert by arithmetic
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
* `CombatQueries` registers two constant requirements.
  OpponentIsWounded requires the attacking player and a defender with
  positive damage. UnitDamageMinimum compares the defender's signed damage
  inclusively with the threshold. It rejects initialization when the
  proposal interface is absent. Both snapshot their result at initialization.

The audited healing functions
make no direct RNG draw.

The manager handles nearby formations, paired units,
siege and roster disposal.
