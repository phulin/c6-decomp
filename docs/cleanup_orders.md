# Cleanup and Retrain orders

The [function records](functions/cleanup_orders.tsv) use the pinned Linux XP2
library. The research workspace had no dedicated cleanup or Retrain trace.
The active handler entries and calls in the local inventory led to these
branches in the library disassembly. The tests use synthetic players, units,
visibility layers and map data. No original engine run was made.

## Clear Contamination

Supply a `Simulation::CleanupOrders::World` with the live builder, [fallout](fallout.md)
manager and local visibility instance. Call `BindBuilder()` when connecting
that world to builder actions. Keep it alive while the builder uses the rules.
Supply valid player slots in the plot yield manager and initializer. The
[dynamic properties](property_effects.md) come from the live player.

At `0x2d99c90` both preview and execution check positive build charges,
Great Person status, movement, fallout at the queried plot and the unit
owner's property `0x457dea47`. An absent value allows cleanup. Only an
invalid player uses the default property map.

Start at `0x2d99d20` reports the observer location when applicable and the
operation start, then reads the unit's current plot. A stale start with no
positive timer stops there. Removing fallout signals the changed timer
before the local visibility check. A visible cleanup reports the action
and signals the unit, plot and player before the charge debit. Remaining
charges finish movement. Spending the last charge on a noncombatant requests
delayed destruction. A combat unit spending its last charge retains movement.
Successful cleanup sets only the action flag. The normal operation manager
handles completion. There is no direct gameplay RNG call.

## Tile recovery

Bound builder, adjacent improvement, removal, harvest and wonder queries
read the live countdown. An explicit wonder fallout manager takes precedence.
Call `RefreshWorker` when preparing a city worker plot snapshot. The capacity
check at `0x286f77c` uses the plot owner's permission. At `0x2bf19d0`
the work check succeeds immediately if fallout does not prevent work. On
a blocking plot it fails for an invalid player. XP2 preserves a true return
value on all valid-player branches, even the one that reads the improvement.

The `PlotHasFallout` requirement uses the shared requirement state machine.
Supply the subject plot, game and unit interface queries and subscription
adapters for fallout changes and movement. Initialize each leaf once.
A matching plot change rechecks the current countdown. A moved unit can
match both the context and the subject, causing two invalidations.
The tests follow removal and natural expiry through this requirement.
Other signal listeners, property producers and final unit disposal remain
external.

## Retrain

At `0x2dab2c0` eligibility always fails. The registered operation is
therefore rejected even on a unit with movement and charges. A direct
call to `0x2dab2d0` reports the start, finishes movement through the
actor's movement services and sets both removal and action flags.
