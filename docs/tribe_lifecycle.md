# Barbarian tribe lifecycle

## Camp destruction and removal

XP2 checks the recursion guard and the destroyed improvement type. A match
decrements the unsigned camp count once, even with no matching tribe.
For each slot at the location, including dead slots, it clears the alive bit
and scans layer ID zero for the first live unit owned by another player.
That owner becomes the rampage target. An empty search preserves the target.
All barbarian units in that tribe with AI type 4 switch to type 3 before
the destruction signal. The clans subscriber notifies living human players
who have **revealed** the camp, in alive order, and logs the tribe index.

Destruction runs after the improvement is removed and before its
replacement. The clan command can still find the dead slot by location and
grant stolen technology boosts. The owner-specific `GetCampForTribe` query
requires a living slot. Neither path erases the historical location.

`RemoveTribe` checks the requested index against the container size, then
searches by stored tribe index. It guards the builder call, decrements the
count, releases the guard and marks just the first match dead. This bypasses
the usual AI changes and tribe destruction signal, even if the builder
dispatches the improvement event. A second removal can underflow the count.

## Combat, pillage and unit expulsion

Expulsion during camp conversion snapshots the component IDs on each
layer separately. Only barbarians of this tribe stay. The single-unit
placement query uses flags 32 and range two. Result 2 moves the unit and
finishes its moves. Otherwise immediate destruction follows any human
notification. This uses the [starting placement](starting_grants.md) subset
and [unit lifetime](unit_lifetime.md). The [conversion manager](tribe_conversion.md) calls this before removing the camp.

It checks
tribe, unit exclusion property `0x850b3362` and current plot owner. Supply the placement validator and
a relocation handler for non-adjacent moves. The query uses flags 32,
range INT32_MAX and a filter rejecting the bribing player's territory.
Only result 2 attempts formation placement with options 1 and validation
flags zero. The actor's queue is then cleared and its activity set to awake,
even when placement fails. Linux XP2 vtable relocations identify Kill at
0x3ab31a8, Clear at 0x3aff8f0 and SetActivityType at 0x3aff948.

## Evidence

Control flow comes from the pinned Linux XP2 library. The research file
`c6-re/tools/linux/small_fixture_camp_clear.py` identifies the original
builder and destruction boundaries. The optional comparison reads the
manager version 5 and single tribe version 15 prefixes in two archived
actions. Field order follows the writers at 0x282d310 and 0x2824c40.

Both captures matched ten fields each. Active camps and scouts drop from
one to zero, alive becomes false, the target changes from −1 to player zero
and boldness drops from zero to −5. Total camps placed, both coordinates,
the scout timer and military count stay unchanged. The combat, movement, pantheon,
rewards and RNG of the full action were outside this comparison.
