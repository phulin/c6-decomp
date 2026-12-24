# Move To melee attacks

[Native function records](functions/melee_operations.tsv) cover attacks on units and districts from Move To. The [ranged combat world](ranged_operations.md) owns the shared dispatch, actors and results.

## Executing an order

`MoveTo::Update` uses two attack predicates and an execution callback at `0x2da4506`, `0x2da4651` and `0x2da467e`. The world, actors, operations and formations must stay alive through resolution, including after a delayed kill.

* Religious targeting precedes a defensible district, then a physical defender. Selection flags 9 or 25 include noncombat units and can exclude air. Actual execution selects again.

## Unit exchange and aftermath

The defender's automation ends before generation. The attacker's fortification and automation end after generation. Pending movement completes before resolution.

The [strength calculation](combat.md) uses the two live unit locations,
the battle plot and the starting grants roster for adjacency. The river mask comes from the battle plot looking
toward the attacker. An explicit combat map or adjacency
lists there override the live adjacency lookup. Execution passes null
results to the modifier calculations. Preview can suppress bonuses for
an embarked defender. Civilian formation class skips the proposal and
both damage draws.

The result stores signed 16-bit strengths, damage, maxima and XP.
Only the defender's damage-from field receives the retaliatory hit. The defender
count follows both XP writes and controls the advance flag.

Melee XP starts at two, adds one for the attacker and adds the base strength ratio with the same ceilings and cap as ranged. Both XP calls use defender cumulative damage against the stock 100 HP threshold for the kill bonus. XP is calculated before retreat adjustments.

Damage, XP and joint-war awards each visit the defender first. The death path can emit relic, defeat and notification calls. Combat capture requires the proposal allowance and matching domains. The attacker's queue clears before the defender's. A surviving attacker pays a directed movement cost with zero remaining budget in the cost query. A second combat defender in any layer, an obstructing visible enemy or an enemy defensible district can prevent advance. A blocked attack charges the attacker alone. An advance charges the formation and checks remaining occupants in reverse for capture and religious effects.

Local visibility before damage selects between individual placement and formation placement. The individual path uses placement options 1 and validation 0 for the attacker. Other members use 3 and 1. [Shared placement](skip_turn.md) handles deployed units, including same-plot placement after a successful combat capture. The shared resolver decrements attacks and can exhaust formation movement after the last attack.

## Victory bonuses and retreat

Unit pairs in melee, ranged, bombard, air and religious combat can earn
victory bonuses. If the attacker dies, the defender wins. Otherwise the
defender must die.

* For each class the flat unit bonus comes first. The player's class block
  suppresses this part. An attacking winner needs a positive bonus and a
  successful class and spawn check. A defending winner can receive any
  nonzero amount without the spawn check.
* The next award is the defeated unit's melee strength times a percentage,
  truncated before adjusting for speed. Both winners require a positive
  amount, class eligibility with spawn and a defeated major or minor.
  The flat bonus block does not control this step.
* Healing through ChangeDamage precedes the loyalty check on the winner's
  current plot. The winner's [player identity](identity.md)
  holds the combat bonuses. The golden age check
  at `0x28cb1e9` or `0x28cb2f5` uses the defeated player. It can augment
  a nonzero bonus, including a negative one.
* After [religious pressure](#religious-combat), a fresh `World::proposals`
  entry uses the original attacker, defender and battle plot. The winner's
  yield rows can grant culture, faith, gold and science through the shared
  starting grants manager.
  A unit takes the later prerequisite, favoring tech on a tie. Without
  a prerequisite, CLASS_ALL_ERAS uses the player's era if present. The
  fallback is the earliest defined era. At `0x28cb78e` a religious row
  replaces the running strength with the loser's religious strength or
  -100 when nonpositive. Later rows retain that value, even if the era
  check skipped the religious grant.
* The four retreat flags apply even outside these combat types. Each
  flagged unit gets a second search with false, in attacker,
  defender, interceptor and anti-air order. A valid result runs the live
  starting grants placement with both flags zero.

### Retreat searches and forced movement

Without those services resolution emits the existing
`force_retreat` step. The defender must be a combat unit that took more
damage than the attacker. The search tests straight away, right and
left in order. A missing first plot ends the attempt. Three blocked
directions cause a second damage change based on average damage with
ten extra attack strength, minus the original hit. This can reduce damage.
A successful retreat completes defender movement before moving the
attacker and checking occupants for capture in reverse order.

The pinned XP2 instructions at `0x28cf430`, `0x28d56d0` and the resolution
call site at `0x28cbef3` support these paths.

## Unit evidence

Starting references under the local c6-re Linux evidence directory include `civilian-capture-attack-into-source.json`, `winning-combat-advance-source.txt` and `wartime-unit-melee-weariness-source.md`. The addresses, branches, call arguments and stock constants were checked against the pinned Linux XP2 binary and base gameplay parameters.

The two cases use `legal-combat-native-8521.json` and `winning-combat-native-7279.json` with frozen native action directories `d8c81c9` and `1f58ce70`. Warrior (0, 131073) attacks Warrior (63, 65536) at (18, 12) from (17, 11) on a 44×26 map. The comparison checks an FNV-1a fingerprint of the 40-byte command body and both 18-byte gameplay RNG records. Move To is runtime slot 19, request flags are zero and the location modifier is 16. The seed and call count change from `0xb3d48262`, 601 to `0x327884b0`, 603.

| Initial defender damage | Final defender damage | Attacker damage | Attacker XP | Final attacker plot |
|---|---|---|---|---|
| 0 | 18 | 36 | 4 | (17, 11) |
| 90 | 100 | 25 | 5 | (18, 12) |

Both attacks leave zero movement and attacks, with the formation marked moved. The wounded defender has delayed death set and an invalid plot after removal. Compared unit offsets include coordinates 28 and 32, damage 65, movement 77, attacks 81, delayed death 123 and attacker XP 2192. Formation offsets include coordinates 8 and 12, movement 20 and moved flag 33.

In both `before-map--1-0.bin` records the attacker's plot 501 starts at
offset 157863, with river mask 3. The defender's plot 546 starts at
160718 and has river mask 56, including direction 3 toward the attacker.
The terrain and feature hashes resolve through the archived gameplay
database to Grassland (0) and Woods (+3). Crossing the river adds five.
These inputs account for the eight points of unwounded defense.

## Religious combat

* Both units use their religious strength. The proposal ends at
  `0x28d522c`, before the defender and attacker rolls at `0x28d5294` and
  `0x28d52fa`.
  Execution passes no results to the strength modifiers. A preview with
  results can suppress defense bonuses for an embarked defender. Both
  rolls use the full Q8 strength. Stored modifiers use AsInt. Simultaneous
  lethal damage saves the side with less excess, favoring the attacker
  on ties. Religious combat has no XP awards.
* Flanking and support count other units with a matching religion on
  adjacent layer 3 tiles, including foreign owners. Both stock bonuses
  start at two per unit. Convert the unit percentage to Q8 and divide
  by 100 before multiplying. Neither rule checks the physical adjacency
  unlock. Territory uses the defender's plot for both units. A matching
  religious majority adds the owning city's signed combat bonus.
* Terrain checks the battle plot. An unset religion
  continues the search in the next layer. A following city grants five
  points, increased to fifteen when its center is the religion's holy
  city. Only the last eligible type
  counts. Each district must belong to
  a city following the selected religion.
* Resolution saves both positions, damages the defender first and
  checks attacker death first. The martyr source `0x6e490dd0` calls
  `Rules::relics` with the victim's owner and uses the saved position.
  After clearing both queues the surviving attacker pays a formation
  movement cost even on a blocked advance. Any visible enemy or rival,
  a second counted defender or a hostile defensible district can block
  placement. The survivor updates heal eligibility.
* After movement the winner can spread religion on defeating a major
  or minor. The pressure origin is the winner's current plot. If the
  unit lacks a religion, try the owner's founded religion and then the
  majority of its cities. The shared post-combat path also handles
  physical combat when the defender has religious strength or the
  winner has land victory spread.

The inventory leads from the shared dispatch at
`0x28cdfcb` and `0x28cbfec` to the unit functions at `0x28d5000` and
`0x28ddac0`. The victory pressure call is at `0x28cb647`.

## District combat and conquest

XP2
rolls district retaliation, garrison damage and outer damage in that order,
including an outer roll with no walls. The ordinary melee wall multiplier
is 15 percent with integer truncation. Urban defenses and the city's melee
restriction suppress adjacent support. Either permanent allowance can
still give full wall damage.

Simultaneous lethal damage leaves the side with less excess damage at one
HP. A tie saves the attacker. Center defeat grants the kill XP rate.
Advance also requires ranged and bombard strengths no greater than melee,
and a naval attacker taking a center must belong to a major. Resolution
damages the attacker first, then the walls and garrison. The attacker earns
XP. The joint-war call at `0x28d79f5` passes the district owner's member
and its zero XP. A surviving attacker invokes capture when the live
garrison reaches its limit. The city damage manager can spare the last HP
against a non-major. After capture, a survivor pays the formation movement
cost even on a blocked advance. Both visible and ordinary advances move
the formation. Only the ordinary branch immediately completes movement.
War weariness uses the original district opponent and current plot owner.

A non-major destroys the captured city. A major invokes the combat
transfer and restores previous occupation data. The pre-transfer signal
sees the source, the post-transfer signal sees the recipient. Update
placement ownership during transfer and keep the district wrapper alive
through resolution. Source city and transfer state references expire on
removal. The resolver does not read the old damage counters after capture.
A human with multiple options receives Consider Raze City.
After a command the manager looks up the city again by location. An
occupied city retained by the attacker can request an external defender
assignment. The returned district is null after destruction. The transfer manager's placement and restoration
limits apply.

## District evidence

The Linux sources include `city-melee-source.json`,
`city-melee-generation-leaves.json`, `city-melee-resolve-leaves.json`
and `city-capture-transfer-contract.md` under `c6-re/evidence/linux`.
The pinned XP2 instructions establish draw order at `0x28d040c`,
`0x28d0468` and `0x28d04c4`, the capture handoff at `0x28d7d7f` and
the combat transfer at `0x28d851d`. The melee wall percentage comes from
the stock base global parameters.

`siege_archive` uses the original action directories under
`linux-small-city-melee/native-small-melee-city-{survivor-2,capture-1}`
and `linux-city-melee-walls/native-melee-city-walls-{1,exhaust-1}`.
Warrior (0, 196610) attacks (29, 0) from (29, 1). The 40-byte order body
and 18-byte initial gameplay RNG record match by fingerprint. The net
unwounded defense strengths of 8 and 11 with walls are inferred from
the rolls.

| Initial damage, garrison / walls | Warrior damage | Warrior XP | Final garrison / walls | Advance |
|---|---|---|---|---|
| 0 / absent | 18 | 3 | 50 / absent | No |
| 0 / 0 | 20 | 3 | 1 / 6 | No |
| 0 / 99 | 20 | 3 | 44 / 100 | No |
| 199 / absent | 12 | 10 | Captured | Yes |

The survivor rows match the final gameplay RNG record, from seed
`0x85de4f29` at call 604 to `0xb6593bdc` at 607. Garrison and outer
damage are read at player 1 file offsets 48261 and 48265. Warrior damage,
movement and attacks are at offsets 65, 77 and 81. XP is at 2240 for
survivors and 2208 on capture.

The lethal case matches the 18-byte RNG endpoint at call 609, seed
`0xe5affbba`. The last two draws come from placement of the new city in
`Transfer`. The transfer flag at `0x28bd1c0` skips starting buildings but
still runs `DoFoundCity` at `0x287ff20`. The full civilization level grants
six plots and the Ancient start adds zero. At row zero the first ring
contains four plots. `AcquirePlots` at `0x28800d0` therefore calls
`GetNextBuyablePlot` twice. The first draw selects the sole Crabs plot
71. Scoring again leaves snow hills 116, 117 and 118 tied. The second
draw selects 118. Restoring the former territory adds 117 back.

The map
reader in `c6-re/tools/linux/map_state_audit.py` gives the previous seven
plot IDs and the final eight from the two map records. The recipient owns
and works 28, 29, 30, 71, 72, 73, 117 and 118. The archive records endpoints,
without an intermediate draw trace.
