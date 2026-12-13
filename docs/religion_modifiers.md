# Religion effects and requirements

The [effect records](functions/religion_effects.tsv) and
[requirement records](functions/religion_requirements.tsv) cover changes
to live [religion](religion.md) and [unit](religious_units.md) components.
The evidence is static disassembly of the pinned Linux XP2 library in
[the handoff](../HANDOFF.md), the active rule and callback entries in
`target/inventory/worklist.tsv` and the archived pantheon states below.

## Effect inputs

Pass resolved definition indices and signed Q8 numeric arguments to the
effect initializers. Missing indices default to −1, numeric values to zero
and flags to false. Whole amounts use arithmetic shift by eight, so raw −1
becomes −1 whole. Supply the belief's founder for spread range and strength
and the belief's religion type for envoy and automatic spread effects.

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
  calculation reads the envoy flag. The new-city automatic spread caller is
  outside this module.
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
no such leaves. The [test](../tests/religion_requirements.cpp) supplies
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
tests](../tests/religion_effects.cpp) use synthetic inputs. No original
engine ran. Modifier resolution, subscription routing from game services
and downstream subscribers are host bindings. The spread order integration
test supplies one such binding and checks unchanged gameplay and map RNG.
