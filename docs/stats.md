# Player statistics

Player activation calls the statistics update at `0x2ba0cf2`.

## Game-wide statistics

Reset zeros all seven scalar statistics and resizes and clears the two tables.
The turn method at `0x2a1c010` is empty. Uninitializing invalidates the
archive ID and removes the construction listener.

The building listener consumes `GameCore::Game::Signals::building_constructed` from
production. The XP2 registry binds the component to its game.

Combat updates the registered kill count after weariness and before
the game signal. Damage alone and support participants
do not qualify.

## Science victory rate

Removal adds its wrapping inverse. The rate changes silently. Activation
applies the accumulated rate to the player's points and a nonzero change
signals the [science requirement](victory.md).

## Great Works

At `0x2b83240` the player statistic counts the Great Works returned by
[the culture query](../src/GameCore/City/Culture.cpp) for each city. Each city starts with an
empty list. Duplicates count and the query skips unresolved work records
and definitions with no object name.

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
3. A cached
   query uses the stored index directly.
4. Save previous favor, read current Congress favor and accumulate only
   positive net gains. `GetNewFavor` returns the signed difference. This
   statistic is independent of favor earned on individual transactions.
5. Changing the rate itself is silent.

Each unit's division truncates toward zero in Q8 before summation. Three
one-point units each at one third health sum to 255 raw units. The final
shift gives zero. The fixed-point evidence is multiplication at `0x1fceb20`,
division at `0x1fe55e0` and conversion at `0x1fccdb0`.

## State

The stock corps and army bonuses are 10 and 17. Only ranged
strength adds the owner's extra formation adjustment among those two attacks.

Scratch players skip the damage subscription.

* Era queries accept resolved graph indices and follow the era's reference
  list, including repeated references. Total counts omit future repeats.
* The improved tile count scans owned tiles and excludes districts, camps
  and pillaged improvements. The percentage uses purchased plot lists for
  the player's cities. It excludes districts, natural wonders and mountains
  from the denominator and accepts any remaining improvement, including a
  pillaged one. Plot district pointers must agree with the city's district
  lookup. Three of five eligible plots give 59 after the Q8 division.
* A transfer matching
  `0xd3fb88ac` updates the revolt or annexation counter. The separate
  disloyalty totals, alliance and governor histories have getters here.

## Diplomatic victory points

Stats registers `m_iDiplomaticVictoryPoints` in the PlayerStats archive. Editing
marks its archive field dirty. Congress, victory and standing requirements
read the bounded Q8 value before conversion to whole points.

Starting grants and matching votes merge all top-level contributions
with the same tooltip hash. The replacement records the whole sum as an
integer argument and precedes other entries of equal priority. A zero sum
leaves no step. The [Congress effect](congress.md) uses a float argument and
a configured priority. Both paths signal the original whole change after
updating the total.

## Evidence

The Linux research in `c6-re/docs/native-arena-stats-logging-effects.md`
distinguishes the subsequent diagnostic `LogStats` call at `0x2ba0d02`
from activation and documents the city query boundary. The local inventory
in `target/inventory/edges.tsv` identifies the activation callees. The
control flow and field accesses were checked against the pinned Linux XP2
library with SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.

## Player save records

The [stream functions](functions/player_stats_stream.tsv) follow the pinned
XP2 operators at `0x2b7c710` and `0x2b7cb00`. Constructor field names and
versioned reads disambiguate the strength and disaster counter order. Versions
20 through 26 store integer diplomatic victory points. Through version 25
the reader doubles them before converting to signed Q8, with wrapping at
both shifts. Version 27 stores a recursive tracked value. Stats resets it first.

The shared tracked stream retains label keys and typed arguments alongside
numeric steps, priorities, IDs, inclusion flags and bounds.
