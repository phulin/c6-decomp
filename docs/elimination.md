# Player defeat and revival

[Implementation](../src/GameCore/Player/Elimination.cpp) · [State and bindings](../include/GameCore/Player/Elimination.hpp) · [Checks](../tests/GameCore/Player/Elimination.cpp) · [Function records](functions/elimination.tsv)

## Binding a game

Construct `Simulation::Elimination::World` with the live [transfer manager](city_transfer.md)
and the scheduler's `TurnEffects`. Use it as the host for
[VictoryManager](victory.md). Keep this host alive until the manager and
its requirement sets have been released. Supply the enabled definitions
before manager initialization and call `InitializePlayer` with the initialized
players. The host recognizes the stock DEFEAT_DEFAULT hash. It resolves
UNIT_SETTLER in the starting unit definitions, assuming unique hashes.
The default test reads current city and unit records, peak counts, delayed
deaths and resolved maximum damage. Defeat notices read the same roster,
including capital flags and unit locations.

For the stock time defeat, set `game.victory` to this manager before
registration so the inverse score condition reads its enabled flags.
For [score and diplomatic victories](victory.md), attach the live player
rosters and upkeep before registration. Each living major needs a scoring
component for score victory. Diplomatic victory reads [Stats](stats.md)
from the player and defaults to 20 required points. Missing components
raise an error when queried. Use the same game for the world turn manager
and the player rosters so the processor dispatches their shared signals.
Other sets come from `other_set`.

In the founding world's dispatch hook, forward `Step::delayed_death` to
`UnitDestroyed`. In the transfer world's signal hook, forward
`Step::destroying` to `CityDestroyed`. The latter supplies the delayed-death
write missing from the transfer-only path, using the city queue's existing
flag. XP2 writes that flag before its dispatch at `0x2a5925e`. The unit
dispatch is at `0x2ba5502`. Their signal offsets match the default defeat
subscriptions at `0x237d601` and `0x237d654`. Both hooks run with the victim
still present. The final test shows these bindings together.

## Ordered effects

When a clan becomes a city-state, its [introduction](functions/player_startup.tsv)
occurs after player setup and before camp removal. Player −1 produces no event.
Other IDs first emit report `0xa4b6c9d5` with the introduction reason and
the player field `0xf06a2af2`. Only a slot that still resolves after reporting
emits the introduction signal. The tests include a report callback that
invalidates the slot before lookup.

* The defeat listener forwards the receiver, player and defeat type. The
  rules handler at `0x2bf15b0` checks the receiver ID only. Even a repeated
  defeat reaches the configuration write and rebuilds the allocation-order
  lists. The scheduler, loyalty and religion views follow those lists.
  Only a change emits life report `0xa0a8f479`.
* All units enter [delayed destruction](unit_lifetime.md) in slot order.
  If COMBAT_CITIES_OCCUPIED_FOREVER is false, inspect living majors' cities
  in order. Clear raw occupation for the defeated previous owner, resolve
  the city again, then emit CityCeded. The signal offset `0x3d8` matches
  the diplomacy subscription at `0x2aa14a2`. The previous owner stays set.
* Captured spies are copied and cleared first. Skip owners who are dead
  or lack a capital. For other owners bind `espionage[owner]` to an
  initialized [PlayerEspionage](espionage.md). It attempts immediate creation
  at the first capital with saved name, level and promotions. Experience
  starts at zero. Failed creations consume their records. Captures added
  during delivery stay in the live collection.
* Player destruction at signal offset `0x900` removes emergency members
  and discards the defeated player's spies held elsewhere. The host invokes
  the optional emergency manager, then captivity listeners in allocation
  order, then the external destruction hook. This subscriber order is a
  local choice. XP2 then sets turn completion with reason `0xb6fa1284`.
  An active player triggers `GameUpdate` immediately, before the victory
  report and any local diplomacy session.
* Liberation requires an existing, previously living, currently dead owner.
  Revival sets scheduler completion, automation and activation flags before
  signal `0x918`, where the victory manager subscribes at `0x2a31b5d`.
  After the life report, resolve the city, add the palace and check production.
  Even a missing city at this second lookup permits the revival report
  `0xad6c0a71`. The listener supplies subtype `0xd2022433`.

## Evidence and limits

The Linux default-defeat evidence listed in [victory](victory.md) covers
the leaf. The Granary fixture's gameplay.sqlite gives the permanent
occupation parameter as zero. The subsequent branches and ordering above
come from the [pinned Linux XP2 binary](../HANDOFF.md), including functions
outside the static worklist. The tests use synthetic game state. No live
or archived elimination outcome was compared. No direct draw appears in
the new functions. The tests check unchanged gameplay and map counters,
while scheduler and creation callbacks may draw in a full game.

Life queries include the [scratch player](initialization.md#player-lookup-and-lifetime).
Defeat and revival use the 64 gameplay slots. Listener scans skip empty
slots and the scratch entry. Keep roster traversals and city
objects stable through callbacks. Supply the liberation signal, placement,
other game listeners, diplomacy requests and reports. Unbound relations
represent no contact or war. The existing scheduler requires a living
major for an active handoff. End-of-game shutdown, full city capture,
spy mission execution and final delayed cleanup remain outside this host.
