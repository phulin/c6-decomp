# Barbarian tribe lifecycle

[Implementation](../src/GameCore/Barbarian/Instance.cpp) · [Bindings](../include/GameCore/Barbarian/Instance.hpp) · [Direct checks](../tests/GameCore/Barbarian/Instance.cpp) · [Function records](functions/tribe_lifecycle.tsv)

## Camp destruction and removal

Call `TribeLifecycle::Bind` once with the same [clan operations](clan_entry.md),
builder, unit lifetime manager and yield map. Keep these objects and the
listener alive through dispatch. Bind appends to the builder's destruction
callback, installs the bribe expulsion handler and optionally appends to
the [pillage](unit_pillage.md) signal. Existing callbacks run first.

XP2 checks the recursion guard and the destroyed improvement type. A match
decrements the unsigned camp count once, even with no matching tribe.
For each slot at the location, including dead slots, it clears the alive bit
and scans layer ID zero for the first live unit owned by another player.
That owner becomes the rampage target. An empty search preserves the target.
All barbarian units in that tribe with AI type 4 switch to type 3 before
the destruction signal. The clans subscriber notifies living human players
who have **revealed** the camp, in alive order, and logs the tribe index.
Notification delivery, log output and additional subscribers are external.

The `clear_camp` test calls `ClanDispersal::ClearCamp` through the real
builder. Destruction runs after the improvement is removed and before its
replacement. The clan command can still find the dead slot by location and
grant stolen technology boosts. The owner-specific `GetCampForTribe` query
requires a living slot. Neither path erases the historical location.

`RemoveTribe` checks the requested index against the container size, then
searches by stored tribe index. It guards the builder call, decrements the
count, releases the guard and marks just the first match dead. This bypasses
the usual AI changes and tribe destruction signal, even if the builder
dispatches the improvement event. A second removal can underflow the count.

## Combat, pillage and unit expulsion

Bind `NpcUnit::record` to the corresponding live player unit when combining
[NPC creation](npc.md) with the player roster. The tribe setter also updates
that record. Keep both rosters current and unlink NPC views before disposal.
Pass the two resolved unit records to `OnCombatOccurred` after damage and
before cleanup. The attacker takes priority for tribe selection. The
defender takes priority for death. A scout loss resets the timer and
decrements scouts. Other friendly losses decrement military unless the
formation class is 1. The three boldness deltas come from global parameters.
A barbarian pillage adds five to the affiliated tribe's raid score.

Expulsion during camp conversion snapshots the component IDs on each
layer separately. Only barbarians of this tribe stay. The single-unit
placement query uses flags 32 and range two. Result 2 moves the unit and
finishes its moves. Otherwise immediate destruction follows any human
notification. This uses the [starting placement](starting_grants.md) subset
and [unit lifetime](unit_lifetime.md). The [conversion manager](tribe_conversion.md) calls this before removing the camp.

A bribe visits the barbarian player's live roster in slot order. It checks
tribe, unit exclusion property `0x850b3362` and current plot owner. Bind
`operations` to the actor's [operation manager](skip_turn.md) with a
formation, cache and movement services. Supply the placement validator and
a relocation handler for non-adjacent moves. The query uses flags 32,
range INT32_MAX and a filter rejecting the bribing player's territory.
Only result 2 attempts formation placement with options 1 and validation
flags zero. The actor's queue is then cleared and its activity set to awake,
even when placement fails. Linux XP2 vtable relocations identify Kill at
0x3ab31a8, Clear at 0x3aff8f0 and SetActivityType at 0x3aff948.

## Evidence and verification limits

Control flow comes from the pinned Linux XP2 library. The research file
`c6-re/tools/linux/small_fixture_camp_clear.py` identifies the original
builder and destruction boundaries. The optional comparison reads the
manager version 5 and single tribe version 15 prefixes in two archived
actions. Field order follows the writers at 0x282d310 and 0x2824c40.

```sh
target/cpp/check_tribe_lifecycle /home/phulin/c6-re/artifacts/linux-camp-{clear,pantheon}/native-1/action
```

Both captures matched ten fields each. Active camps and scouts drop from
one to zero, alive becomes false, the target changes from −1 to player zero
and boldness drops from zero to −5. Total camps placed, both coordinates,
the scout timer and military count stay unchanged. The test supplies the
dead scout, its affiliation, the attacker's occupancy and the scout loss
parameter. It checks the two listeners only. The combat, movement, pantheon,
rewards and RNG of the full action were outside this comparison. Other
checks use synthetic inputs and include zero gameplay draws during
dispersal and bribe. No live engine run was performed.
