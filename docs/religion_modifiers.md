# Religion effects and requirements

The [effect records](functions/religion_effects.tsv) and
[requirement records](functions/religion_requirements.tsv) cover changes
to live [religion](religion.md) and [unit](religious_units.md) components.
The evidence is static disassembly of the pinned Linux XP2 library in
[the handoff](../HANDOFF.md), the active rule and callback entries in
`target/inventory/worklist.tsv` and the archived pantheon states below.

## Effect inputs

The [factory products](effect_interface.md#religion-dispatch) read named
arguments from the modifier definition. Definition indices default to −1.
Whole amounts use arithmetic shift by eight, so raw −1 becomes −1 whole.
The inquisition charge count defaults to −1. Condemnation favor and the
numeric prohibition flag default to one. Belief effects read the founder
and religion from the subject on every application and removal. The
remaining standalone unit effects still take resolved arguments.

* Distance changes add with 32-bit wrap. The distance effect reports
  `SupportsRemove() == false` at `0x2353bd0`, although direct removal
  subtracts the change. Strength overwrites the base, enhancing technology
  and extra percentage. Removal resets all three. Supply possession of the
  selected technology when calculating pressure.
* City pressure stacks with player and project percentages. The ignore
  flag feeds the existing check for pressure from a religion other than
  the recipient owner's founded religion. Suzerain adoption, all follower
  beliefs, majority founder benefits, ignore pressure and no foreign spread
  set the inverse configured value on removal.
* The religion's envoy and automatic spread effects fail if the record is
  missing. Removal returns false and leaves the flag alone. The city follower
  calculation reads the envoy flag. [City founding](found_city.md) reads
  the automatic spread flag from the same religion record.
* Unit eviction and foreign bonuses add signed amounts. A flat initiation
  yield replaces both fields. Removal clears them. Population grants append
  positive entries, and removal of a positive grant erases every identical
  pair. The land victory spread effect reads its flag but always increments
  the counter on application and decrements on removal.
* Bind one `PlayerUnits` counter per player through the retained modifier
  owner. Attachment and detachment update that counter separately from
  application to a unit. Future unit initialization from this counter remains
  external. The building effect changes even zero charges. The unit effect
  only changes positive charges. Removal rereads charges after the report
  and requests delayed death through the lifetime manager only on exactly
  zero. The indirect call at `0x235b760` uses slot `0x68`, delay true and
  responsible player −1.

## Promotions and rewards

[Training](training.md) reads extra promotions from the same city religion
used for majority. The district and improvement [plunder](unit_pillage.md)
effects change separate counters on the unit's religion. All three effects
add signed whole amounts and subtract those amounts on removal. The caller
at `0x28b9de3` reads promotions after initializing the unit. The plunder
calls at `0x28ded05` and `0x28dee9d` are also captured in
`c6-re/evidence/linux/pillage-source/instructions.json`.

The [envoy](envoy_orders.md) pressure effect looks up the subject's religion
type. A missing record returns false. Despite its name,
`SetAwardsEnvoyReligiousPressure` at `0x2428e70` adds to the signed counter.
Removal returns false and retains the accumulated amount. This counter is
independent of the flag that grants an envoy for conversion.

For an [emergency](emergency.md) pressure reward, pass the modifier owner
to the initializer and resolve it with `EmergencyQueries::key` on application.
A missing interface or emergency returns true with no change. A target with
no founded religion returns false. The burst copies member religion types
in order, including duplicates, before any callbacks. Each ever-alive city
within the inclusive range of the subject gains the target religion's pressure
with responsible player −1. The city then loses that much pressure once for
each copied type other than −1, with the emergency target responsible.
Both phases can immediately change followers. Reason 11 has no separate
gameplay branch. The [test](../tests/GameEffects/Effects/Religion.cpp) attaches the
reward through `ApplyRewards`, mutates membership during a callback and
checks attribution, wrapping distance, order and unchanged RNG.

The [relic grant](functions/village.tsv) accepts a resolved `RelicSource`
string and hashes nonempty values. Its default is the invalid hash.
`GameEffects::Effects::GrantRelic::Apply` takes the live player and [relic manager](relics.md).
It copies the capital location once and attempts creation for every positive
counted grant. Both application and removal return false. The [village
checks](../tests/GameCore/Player/Goody_Hut.cpp) cover missing capital, slot exhaustion and
gameplay RNG consumption. The modifier dispatcher and context bindings
remain external. These reward checks use synthetic inputs and static XP2
evidence without a live engine comparison.

## Belief yields, faith and pressure

The two belief yield effects hash `BeliefYieldType` with the existing
type hash function. The switch at `0x21f1150` returns one of the six
[belief yield kinds](religion.md) or −1. Application appends the whole
amount, divisor, district and yield to the player's ordered list. A
synthetic player turn combines two district awards and three follower
penalties into a gain of 640 Q8 faith.

The building and unit effects read the religion type from the belief
subject and reject a missing record. Both append definition indices, retaining duplicates.
Use `GameCore::Game::Religion::IsUnitEnabledByThisReligion` for the training predicate
and `IsEnabledByThisReligion` for buildings. The first enabled building
of the player's founded religion is its worship building. Bind
`CityYields::worship` to return a fresh `WorshipYields` view for each query
with the founder ID, `GetWorshipBuilding(game)` and the founder's
`worship_modifiers`. The view borrows the current rows until the next
mutation. A domestic city receives founder-only and general rows. The
building purchase discount reads the founder's separate counter. The
[tests](../tests/GameEffects/Effects/Religion.cpp) bind both price and yield queries.
Training, purchasing and yield managers still need the host's founder
and definition lookups.

The following effects have unusual return values. The disassembly for
dispersal also matches the prior annotation at `0x234e730` in
`c6-re/evidence/linux/pantheon-rites-effects-source.json`.

| Effect | Apply | Direct removal |
|---|---|---|
| Dispersal faith | Adds, returns false | Subtracts, returns true |
| Harvest faith and remove-feature faith | Add to separate counters, return false | Unchanged, return false |
| Natural wonder relic | Adds, returns false | Subtracts, returns false |
| Belief yields, enabled units and buildings, worship multiplier | Append, return true on success | Unchanged, return false |

Both [harvest handlers](harvest.md) read the harvest modifier, at
`0x2d9f8c7` and `0x2dc75ea`. The separate chop counter has no observed
consumer here. The relic and harvest effects report no removal support.
Trade pressure adjusts destination before origin, with each flag
independent. Supply both signed counters to the route pressure queries.
Holy site and ally capital effects set the inverse configured flag on
removal. The existing city pressure query reads the flags directly
through the player getters. The Great Person bonus changes the amount
used by the [activation listener](religion.md). The same-religion wall
attack effects increment or decrement counters in the attacker's player
religion. District damage and the player religion stream use those same
counters. The class-specific modifier requires an initialized array and
a valid promotion class. The simulator checks the bounds before editing.
Combat uses its loaded promotion class catalog for hash and index lookup.

## Requirement bindings

Keep the `ReligionQueries` instance, world and signals alive for the lifetime
of the leaves. Supply modifier interface lookups, current turn, live city
identifiers and the religion manager's complete city list in player and city
order. Each leaf replaces its signal subscription when initialized again.
Forward events synchronously from the corresponding religion callbacks.

| Signal offset | Event | Retest condition |
|---|---|---|
| `0x420` | City pantheon | Subject player owns the city, or subject city ID matches |
| `0x438` | City conversion | The predicate determines which owner or city ID to check |
| `0x1758` | Religion founded | Both no-religion predicates retest on every founding |
| `0x1c8` | Belief added | The belief index matches, regardless of founder and religion |

`CityFollowsPantheon` and `CityFollowsReligion` compare city IDs alone on
invalidation. For a religion context, minority followers count when the
city owner gains all follower beliefs. For a player context the city's
majority must match that player's founded religion.

`FoundedNoReligion` checks context and `PlayerFoundedNoReligion` checks
subject. Both return Met for missing players and NeverMet for any founded
type other than −1. `PlayerIsReligionFounder` is permanent. It accepts a
matching type and founder pair, or the subject's majority religion with
the corresponding founder benefit. `PlayerMajorityReligionIsOwner`
checks membership of the founder in the context team.

`PlayerFoundedOurReligion` compares the context player's strict majority
of cities against the subject's founded religion. A conversion in a context
city triggers retesting only if the old or new religion matches the founded
type. The two reception checks instead retest for any conversion in a
context city. Both require a positive founded type. One matching city
satisfies receipt. The negative predicate also requires elapsed turns since
founding to reach the whole `FoundingDelay`. Advancing the turn alone emits
no signal here. Its missing religion record branch returns Met at
`0x2388a2f`. A consistent single manager always resolves that record
after looking up its founded type.

## Archived comparison and limits

The supplied `c6-re/tools/linux/pantheon_initial_inputs.py` projects the
callback ring from `native-small-pantheon-1`. The phase 4 comparison in
`c6-re/artifacts/pantheon-inputs-1/pantheon-callbacks-after.json` has
belief object 286, belief index 15, founder 0 and religion type 0. The
subscriber entry `0x2403900` forwards through `0x2403940` to the
`PlayerHasPantheon` callback at `0x2403950`. The before projection had
no such leaves. The [test](../tests/GameEffects/Requirements/Religion.cpp) supplies
the selected pantheon and compares the following state values using a
single-member TestAll set.

| Subject | Native leaf / set IDs | Leaf / set state |
|---|---|---|
| 0 | 18927 / 18928 | 0 / 0 |
| 1 | 18929 / 18930 | 1 / 1 |
| 62 | 18931 / 18932 | 1 / 1 |
| 63 | 18933 / 18934 | 1 / 1 |

This checks eight final fields. It does not establish creation order or the
exact set definition. The other requirement checks and the [effect
tests](../tests/GameEffects/Effects/Religion.cpp) use synthetic inputs. No original
engine ran. Modifier resolution, subscription routing from game services
and downstream subscribers are host bindings. The spread order integration
test supplies one such binding and checks unchanged gameplay and map RNG.
