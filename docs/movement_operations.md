# Unit movement operations

[Function records](functions/movement_operations.tsv) cover 43 Linux XP2
addresses. The four handlers use the [operation registry](unit_operations.md)
and [unit queue](skip_turn.md).

## Setup

Load the operation definitions in collection order. Give
`Registry::RegisterAvailable` a `Worlds` with `movement` pointing to a
`movement_operations::World` for Move To Unit and Swap Units. Embark and
Disembark register without this binding. Bind each unit's context to the
registry. Keep the worlds, registry, units and their formation views alive.

* `find` resolves a player and unit ID to a live operation manager.
* `placement` returns the actor's [movement](movement.md) placement rules
  with ordered occupancy by layer, plot data and definition indices.
  `edit` resolves a live occupant to its operation manager. Use the same
  units, map, owner, formation members and placement rules as the pathfinder.
* `city_cost` is the integer city movement cost. Set up movement services,
  placement effects and a path cache per formation. Each member needs its
  own operation queue. The tests bind the ordinary adjacent land profile.
  Exceptional placements still require the full placement callback.

## Observed behavior

Embark and Disembark inherit Move To's location factory. Both return false
from CanStart for all inputs. A direct Start sets the action byte and leaves
the removal byte alone. The handlers do not change embarked state. Shore
movement checks remain in placement and pathfinding.

Move To Unit reads a player and unit through the [shared unit reader](formation_commands.md).
CanStart checks the target's immobility and compares its location with the
preview plot. Update returns false without moving. At `0x2da4f2b` a nonzero
unit pointer jumps straight to the write of the completion flag. Thus a
distant live target completes on the first check. The timer adds the step
count with 32-bit wrap when both locations match and otherwise caps the
base at two. TimerComplete forwards to the always-false ChangeSelectionCycle.

Two paths for bad inputs are partial. Native CanStart calls IsImmobile
before checking the resolved pointer and assumes a supplied plot when
comparing locations. Here a missing target or plot fails admission.
Native CheckComplete reaches GetLocation on a null target after lookup
failure. Here that case throws instead. GetTargetPlot independently handles
lookup failure by returning null.

Swap Units reads the requested location. The direct request constructor
writes both flags and modifiers. Argument-map requests can distinguish them.
Selection requires an adjacent plot, positive movement and no movement
into a zone of control. An actor that has spent movement first runs the
const TestMoveTo with flag 4. The search scans destination occupants in
layer order and checks owner, formation class, movement, zone of control
and ability to pay the origin plot's Q8 cost. Fresh candidates can
overspend. Both mutable TestMoveTo calls use flag 4 and may populate path
caches during CanStart.

Start sets removal before repeating selection. It clears and wakes the
other members of the actor's formation, saves the actor's origin and moves
the formation with the modifiers ORed with 4. Then it clears and wakes
every member of the selected formation, reads the modifiers again and
moves that formation to the saved origin. Neither return status gates the
next effect. There is no rollback.

## Evidence and limits

The supplied c6-re registry notes and
`artifacts/linux-operation-registry/native-1.json` (SHA-256
`d8a43667523e9385bfa9ac35594027609b26d7755551c0bab46d226917899901`)
give four observed positions among 63 slots. The test supplies these
positions and synthetic hashes elsewhere. It checks handler IDs, hashes,
reverse lookup, class and parameter kind.

| Operation | Slot | Hash | Factory RVA |
|---|---:|---|---|
| Disembark | 8 | 0x324e52e7 | 0x2da4d30 |
| Embark | 9 | 0x1124b3d3 | 0x2da4d30 |
| Move To Unit | 20 | 0x59047564 | 0x2da5100 |
| Swap Units | 49 | 0x7fa205d1 | 0x2db7b30 |

The pinned Linux XP2 module has SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
Static checks included the initializer at `0x2d77d80`, the handler bodies
and the relocations for Clear, SetActivityType, AreSameFormationClass and
GetMovementCost. The local adapter passes the derived shore hash through
a protected constructor and converts the scalar argument map for SingleUnit.
The execution tests are synthetic. They include a two-formation exchange,
rejected orders, path cache changes, ordered placement and movement debits,
a failed first move and a failed return. The handlers contain no direct
RNG calls. Subscriber behavior, full state and RNG parity were not compared
with a running engine.

After building the checks, run
`cargo nextest run --locked -E 'test(=movement_operations) | test(=unit_operations) | test(=formation_commands) | test(=skip_turn) | test(=movement)'`.
