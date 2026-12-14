# Unit movement operations

[Function records](functions/movement_operations.tsv) cover 87 Linux XP2
addresses. The seven handlers use the [operation registry](unit_operations.md)
and [unit queue](skip_turn.md).

## Setup

Load the operation definitions in collection order. Give
`Registry::RegisterAvailable` a `Worlds` with `movement` pointing to a
`Simulation::MovementOperations::World` for Move To Unit and Swap Units. The
`WaitFor::Register(registry, world)` handler uses only the unit lookup.
`RouteTo::Register(registry)`, Embark and Disembark require no world.
Bind each unit's context to the registry. Keep the worlds, registry, units
and their formation views alive.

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

CanStart rejects missing parameters and invalid IDs before roster lookup.
A valid ID requires a live unit. XP2 calls IsImmobile before its null
check at `0x2da50bb`. Only a mobile target requires a comparison plot.
The visibility flag and output map have no effect. CheckComplete reads the
shared ID again. An invalid component fails the lookup without visiting a
roster, as in GetUnit at `0x2c15810`. The missing-target branch computes
an invalid location address at `0x2004620` and reads it in the comparison
at `0x1fe29c0`. The simulator throws `std::invalid_argument` at these
invalid reads and leaves completion unchanged. GetTargetPlot independently
handles lookup failure by returning null.

Route To uses the shared location payload. CanStart and Update always
return false. CheckComplete compares the current and requested coordinates
but discards the result and leaves the completion flag unchanged. Its
target lookup, timer arithmetic and selection cycle use the same rules
as Move To for a supplied location. Calling Start directly when the unit
can move emits the started report with subtype `0x411ac6df` and argument
zero, then report `0x4b28bc37` with just the actor. Neither report changes
the StartData flags. Standard admission rejects this operation before Start.

Wait For uses the same unit target and wire format as Move To Unit.
CanStart always succeeds at the handler level. CheckComplete sets done
if the target ID is invalid, the unit is missing or its timer is nonpositive.
A busy target sets the actor's timer to one and leaves all processing
fields unchanged. A movable formation can therefore reach Continue's
100-step limit on a single activation. The actor then waits for its timer
to clear. On the next activation, the same target is resolved again.

`WaitFor::Insert` uses the actor's bound registry. Missing registration
leaves the queue unchanged. It records the target component, turn,
activity and automation, pushes the new node ahead of all existing orders,
then reports the numeric operation ID. This direct insertion bypasses Add
and activation. The queue helpers preserve shared parameter ownership,
and removal matches the address of a slot even with duplicate values.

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

## Automate Explore

Bind `Worlds::exploration` to a live `Simulation::MovementOperations::Exploration`.
The caller supplies `find_exploration_point` and `get_influence` for the
owner, and `can_promote` for the live unit. Set the resolved formation class
and domain on the movement unit. Movement uses the same formation, path
cache and placement services as Move To. The path cost queries include
hills and the count of adjacent unrevealed plots.

Only a human owner with formation class 0 or 3 and domain 2 or 0 passes
the visibility check. For full admission, CanStart applies the class and
domain gates, then queries the destination with flags `0x42` and the first
point flag set. It does this even for a nonhuman owner. Admission requires
a human owner and a valid coordinate. The handler ignores the location
payload, modifiers and preview origin.

Supply `Exploration::plots` for full checks with a result map, including
any cycling attempts. With output requested the handler rejects and records
the first applicable reason in `Results::reports` under key `0x87150719`.
It checks the destination for a tribal village, then membership in a group
of two or more, positive influence at the unit and promotion availability.
The village report includes the improvement index for the host to resolve.
Queue activation passes null at `0x2da282d` and skips all four checks.

Update stops on delayed death, exhausted movement, any nonzero influence,
a promotion or a formation count other than one. Otherwise it queries a
point with flags `0x1042` and then checks for movement into a zone of
control. A single scratch vector survives repeated point queries within
one Update. Each valid point can cause multiple calls to formation MoveTo
with those same flags. The inner loop repeats while the result is positive
and the unit changes location.

A stop before the first MoveTo sets the completion flag and preserves any
remaining moves. A movement attempt clears the completion flag, even if
the unit stays put. No net progress or an invalid later point triggers
FinishUnitMoves. Other interruptions preserve the remaining movement.
Update returns false and changes only the completion field of the processing
data. CheckComplete returns false without writing it. The ordinary queue
can therefore retain the order for a later turn, or call Update again if
the formation can still move.

## Evidence and limits

The supplied c6-re registry notes and
`artifacts/linux-operation-registry/native-1.json` (SHA-256
`d8a43667523e9385bfa9ac35594027609b26d7755551c0bab46d226917899901`)
give seven observed positions among 63 slots. The test supplies these
positions and synthetic hashes elsewhere. It checks handler IDs, hashes,
reverse lookup, class and parameter kind.

| Operation | Slot | Hash | Factory RVA |
|---|---:|---|---|
| Automate Explore | 1 | 0x9c0b44c6 | 0x2d963b0 |
| Disembark | 8 | 0x324e52e7 | 0x2da4d30 |
| Embark | 9 | 0x1124b3d3 | 0x2da4d30 |
| Move To Unit | 20 | 0x59047564 | 0x2da5100 |
| Route To | 35 | 0x411ac6df | 0x2dab620 |
| Swap Units | 49 | 0x7fa205d1 | 0x2db7b30 |
| Wait For | 53 | 0xcbb2f941 | 0x2dba360 |

The pinned Linux XP2 module has SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
Static checks included the initializer at `0x2d77d80`, the handler bodies
and the relocations for Clear, SetActivityType, AreSameFormationClass and
GetMovementCost. For Wait For the operation manager vtable resolves
`+0xd0` to SetTimer, `+0x130` to GetPushNodeDefaults and `+0xf0` to GetQueue.
The waiting and route tests cover argument maps, direct handlers, queue
execution and a synthetic save round trip. Their parameter accessors
assume a matching payload type. Missing required parameters throw at the
point where XP2 dereferences them. The local adapter passes the derived
shore hash through a protected constructor and converts the scalar argument
map for SingleUnit.

For Automate Explore, static checks used the XP2 bodies at `0x2d95da0`
through `0x2d96480`, the c6-re registry inventory and the active dispatch
sites at `0x2da2305`, `0x2da1ffe` and `0x2da1e67`. The deleting destructor
at `0x2d96450` has no gameplay logic and uses normal C++ ownership here.
The tests exercise two steps toward one external destination, resumption
after movement restoration, and interruptions before and after movement.
They omit native logging, string localization and AI choice generation.

The execution tests are synthetic. They include a two-formation exchange,
rejected orders, path cache changes, ordered placement and movement debits,
a failed first move and a failed return. The handlers contain no direct
RNG calls. Subscriber behavior, full state and RNG parity were not compared
with a running engine.

After building the checks, run
`cargo nextest run --locked -E 'test(=movement_operations) | test(=unit_operations) | test(=formation_commands) | test(=skip_turn) | test(=movement)'`.
