# Player statistics

[Stats](../include/c6/stats.hpp) models the gameplay state updated at the
player's statistics step, including the activation call at Linux XP2
`0x2ba0cf2`. The [function records](functions/stats.tsv) link each body
to its [direct checks](../tests/stats.cpp).

## Game-wide statistics

[GameStats](../include/c6/game_stats.hpp) holds global unit and building
construction counts, alliance and free city statistics and a kill count.
Initialize it with the shared game signals and definition counts. Reset
zeros all seven scalar statistics and resizes and clears the two tables.
The turn method at `0x2a1c010` is empty. Uninitializing invalidates the
archive ID and removes the construction listener.

The building listener consumes `GameSignals::building_constructed` from
production. When using this signal, leave the completion's direct
`BuildingStats` hook unset to avoid counting the same event twice.
The host supplies calls to `UnitConstructed` and producers for the
alliance and free city statistics.

Bind `ranged_operations::World::game_stats` to update kills after
weariness and before the game signal. This replaces the host statistics
step. The [combat test](../tests/ranged_operations.cpp) checks that a
delayed death on either main participant counts once, including when
both participants have the flag. Damage alone and support participants
do not qualify.

## Science victory rate

`AdjustPlayerScienceVPPerTurn` adds the resolved amount in raw signed Q8.
Removal adds its wrapping inverse. The rate changes silently. Activation
applies the accumulated rate to the player's points and a nonzero change
signals the [science requirement](victory.md). The direct test stacks two
65/256 adjustments and crosses a fractional threshold in both directions.

## Great Works

At `0x2b83240` the player statistic counts the Great Works returned by
[the culture query](../src/tourism.cpp) for each city. Supply the same
`congress.visitor_stats` view used by tourism. Each city starts with an
empty list. Duplicates count and the query skips unresolved work records
and definitions with no object name. The [roster test](../tests/tourism.cpp)
uses two synthetic cities and changes the live slot contents.

## Activation

`DoTurnActivate` at `0x2b7fc20` writes these values in order.

1. Calculate strength for all units, then air, land and sea. Each matching
   unit contributes the larger of melee and ranged strength scaled by its
   remaining fraction of maximum health. This loop includes units awaiting
   removal. The combat unit counts separately exclude them and also consider
   bombard strength.
2. The all-domain calculation includes one twelfth of the treasury balance
   before the final arithmetic shift. Cache that gold contribution separately
   as a whole number. A query excluding gold subtracts this cached integer
   from the cached total. For example, 22 points of unit strength and 18 gold
   yield 23 including gold. With 22.5 points of unit strength the same gold
   yields 24 including gold and 23 excluding gold.
3. For each yield definition, sum the live `CityYields::GetYield` results
   in city order and write raw signed Q8 at its collection index. A cached
   query uses the stored index directly. Only the live path special-cases
   the missing yield `-1`.
4. Save previous favor, read current Congress favor and accumulate only
   positive net gains. `GetNewFavor` returns the signed difference. This
   statistic is independent of favor earned on individual transactions.
5. Add a nonzero science victory rate, including a negative rate, then signal
   the player. Changing the rate itself is silent.

Each unit's division truncates toward zero in Q8 before summation. Three
one-point units each at one third health sum to 255 raw units. The final
shift gives zero. The fixed-point evidence is multiplication at `0x1fceb20`,
division at `0x1fe55e0` and conversion at `0x1fccdb0`.

## Borrowed state and supplied inputs

Construct `stats::Stats{treasury, congress}` using the player's live managers.
The Congress object supplies the player ID, met set and shared diplomatic
victory total. Supply city and unit views in container order. Unit views
borrow the live melee and health record and supply domain, base ranged and
bombard strengths, modifiers, formation availability, levies and religious
charges. The stock corps and army bonuses are 10 and 17. Only ranged
strength adds the owner's extra formation adjustment among those two attacks.

Set definition sizes and player views before initialization. The default
configuration has six yields in ascending order. Supply `yield_order` for
other definition orders. `Initialize` binds the starting grant player,
clears observations, requests event subscriptions and resets statistics.
Scratch players skip the damage subscription. Bind the score view for
building and pillage queries. Reset clears starting strength maxima, pillage
and diplomatic progress on the bound components, so initialize before
applying starting grants. The host owns subscription handles and refreshes
borrowed views when player containers change.

* Era queries accept resolved graph indices and follow the era's reference
  list, including repeated references. Total counts omit future repeats.
  The strongest trainable unit queries take a supplied `CanEverTrain`
  predicate and favor the later definition on equal strength.
* The improved tile count scans owned tiles and excludes districts, camps
  and pillaged improvements. The percentage uses purchased plot lists for
  the player's cities. It excludes districts, natural wonders and mountains
  from the denominator and accepts any remaining improvement, including a
  pillaged one. Plot district pointers must agree with the city's district
  lookup. Three of five eligible plots give 59 after the Q8 division.
* Supply the transfer-time city owner, event effect operator hash or a
  missing definition, and resolved per-player damage. A transfer matching
  `0xd3fb88ac` updates the revolt or annexation counter. The separate
  disloyalty totals, alliance and governor histories have getters here.
  Their producers remain external.
* Diplomatic points use the existing Congress Q8 total and ordered top-level
  steps. Updating a tooltip hash removes all its steps and appends their sum
  plus the change, then signals the original whole change. Localization,
  generic nested step editing, serialization metadata and CSV output are
  outside this component.

## Evidence and limits

The Linux research in `c6-re/docs/native-arena-stats-logging-effects.md`
distinguishes the subsequent diagnostic `LogStats` call at `0x2ba0d02`
from activation and documents the city query boundary. The local inventory
in `target/inventory/edges.tsv` identifies the activation callees. The
control flow and field accesses were checked against the pinned Linux XP2
library with SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.

The direct tests use synthetic inputs. They cover the ordering of callbacks,
rejected updates, rounding, caching and event filtering. The reconstructed
code has no direct RNG calls. Supplied callbacks and producers can have
additional effects. No original-engine run or recorded turn comparison was
performed for this component.

```sh
cmake --build target/cpp --target check_stats check_ranged_operations check_victory
cargo nextest run --locked -E 'test(=stats) | test(=ranged_operations) | test(=victory)'
```
