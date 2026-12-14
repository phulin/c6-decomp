# City and district ranged strikes

The [function records](functions/city_range_attack.tsv) cover the RangeAttack
handler and the district attacker path. The [tests](../tests/GameCore/City/Commands/RangeAttack.cpp)
use both [city command requests](city_command_requests.md) and direct calls.

## Live bindings

Set `CityCommandContext::range_attack` and `center_district`. Resolve district
IDs in the command world and the range manager against the same live city.
A city target selects its center. A district target selects that district.
Each `District` borrows the city's buildings, combat, defense inputs and the
`GameCore::District::Combat` restored by [activation](city_turn.md). Keep the owner’s
trained ranged statistic, district status, definition range, range modifier
and garrison current. Include the minimum strike strength in the statistic.

Use one map and unit roster for the sight and placement managers. Supply
placement plot attributes (including district defensibility), war and
alliance tables, sight layers and the team visibility query. Resolve each
defender's operations and experience to the live unit. Damage and death use
the existing [combat](combat.md) manager and its effects. The death request
is delayed. Keep unit references valid through the final combat signal.

## Admission and attack

* The handler checks remaining attacks and positive strength, then pillage
  and completion. A valid location requires distance, district line of sight
  with a null unit, and a legal defender. Preview still tests combat legality.
* An invalid location asks whether a strike is available. Without results,
  stop at the first legal target. With results, retain all sight-list plots
  within range in native order. The array at key `0x7341ab55` contains plot
  indices. The array at `0x257d8b5f` contains `0x34fec04d` for legal attacks
  and zero elsewhere. An empty list leaves the result map untouched.
* A defensible enemy district protects its occupants. The district defender
  search walks layer zero, skips delayed deaths and friendly units, applies
  owner, war, combat, visibility and movement filters, and keeps the first
  highest melee strength. Admission uses flags 1. Execution uses 9, allowing
  a noncombat defender on the second lookup.
* A valid location starts the strike. The handler also issues the local base
  report for an invalid location or a failed combat start. The local return
  value indicates whether it fired. Accepted messages request blocker updates
  in both the command manager and the message.

## Results and effects

Use stock combat parameters. The attack base and modifier each include the
city ranged strength adjustment. Damage to outer defenses, or to the garrison
if there are no outer hit points, reduces the attack using the garrison's
reduction modifier. Unit defense uses the district wound multiplier, then
fuel. An embarked defender unable to fight stops there. Ranged attacks skip
river and support bonuses. Bind [strength queries](combat.md#district-strength-and-diplomatic-bonuses)
in `Modifiers::terrain`. Supply other additive bonuses in `other_defense_q8`.
Proposal adjustments can use an active ID or supplied whole points. Forget the proposal before the
single damage roll. The public average calculation skips the draw.

The district overload first binds the source and defender, overwrites the
target with the defender's current location and stores the requested type.
Bit `0x80` preserves existing support members. Otherwise both support
references clear. The district versus unit case adds no new support even
for a supplied special generator. A missing combat type invokes inference.
An ordinary district needs positive strength and range to infer ranged
combat. The inference step ignores spent attacks. Supplying an explicit
type skips inference.

The [shared experience rule](ranged_operations.md) gives an eligible combat
defender two points, independent of level or XP multiplier. The live
experience manager can still reject the award. The city retreat lookup
distinguishes missing rows from failed and successful searches. The
[shared generation pass](ranged_operations.md#shared-combat-dispatch)
checks all four members even on failed dispatch. A valid retreat plot caps
damage at one remaining hit point. Lookup and relocation remain external.

Resolution cancels automation, reports the combat, consumes a district attack,
applies damage, then awards experience including joint war sharing. The last
eligible major supplies the joint war bonuses. That major and its allied
cobelligerents compete for a single award to the closest combat unit in
range, excluding the original player and promotion-ready units. Supply
per-player plunder and experience range values. Absence means no bonuses.

Death, relic, notification and district events use supplied subscribers. The
defender queue clears before the district event. District strikes skip the
unit-only post-combat awards. Bind `weariness` for major pairs to supply live
diplomacy, declaration points and multiplier adjustments. Also supply the
world era warmonger points. A district attacker always pays the foreign rate.
The defender can receive the domestic adjustment and incurs additional
weariness on death. Sentry wakes before statistics and the global combat
signal. The defender's player signal requires two units, so a district
strike omits it. A location-only result uses the owner of the target plot.
The ICBM generation and resolution callees use optional bindings. Generation
fails without its binding. Reports, subscribers and battle history remain
external. The simulator omits presentation.

## Evidence

The pinned Linux XP2 ELF has SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
Static sources include the named symbols and calls in that image and
`c6-re/evidence/linux/city-strike-source.json`, `city-strike-annotations.json`
and `citystrikecompletion-guards.json`. The two major players' weariness
branch was traced in the ELF beyond the survivor guards. The type, support
and retreat branches were checked in the same image at `0x28cc990`,
`0x28cd390` and `0x28cdef0`. The four member indices are in read-only data
at `0x2f25460`. The second adjustment to damage credit follows the
post-write read at `0x28ce1b0`. Stock constants
come from the Linux Base gameplay global parameters.

The archived case comes from `c6-re/native/linux/small_fixture_city_strike.h`
and `c6-re/artifacts/linux-small-city-strike/native-small-city-strike-1/action`.
The test checks `command.bin` by length 36 and FNV-1a fingerprint `0xba1130f3`.
It compares `city-strike.jsonl` and the phase 1 and 4 gameplay RNG fields.
City 65536 at (18, 11) has walls at index 6 and range 2. The strike against
player 63's Warrior 65536 at (19, 12) is legal. Attacks fall from one to zero,
damage rises from zero to 11, and experience stays zero. The gameplay seed
changes from 3017048674 to 184651763 and calls from 601 to 602. Resets and
locks remain zero and the synchronous byte remains one.

The test constructs its own city, district and unit state. The +3 plot defense
is a supplied value consistent with the damage. The archived terrain remains
unverified. Other checks, including
the event order, lethal outcomes and major-player diplomacy, are synthetic.
No engine ran.
