# Unit operation queues, Skip Turn and Move To

`skip_turn::UnitOperation::Execute` checks the player and finds the live
unit through supplied lookups. Invalid players and missing units stop there.
For a resolved actor, `Manager::Execute` is a shortcut. Calling it without
arguments delivers a parameter-free Skip Turn with USE_REQUEST and both flags
false. Both paths call Add, process pending diplomacy, then update the owner's
end-turn blocking state even if insertion or activation failed. The local
`Result` describes the last branch taken. The original message returns void.

The manager borrows the unit, operation state, context, effects and formation
path cache. For continuation, supply a shared `FormationState` with the actual
movement formation, its location and member lookup. Keep the actor's own
location in `Operations`. Use the numeric runtime IDs for queue entries and
script calls. The event hashes are separate. The two handlers use the
registered IDs from `Context`, with extra handlers supplied through
`Context::handlers`. Supply distinct IDs, stable registrations and live
member references. The disabled inputs cover Move To and the other requested
operation separately. The friendly count for Skip Turn is the resolved
formation query at the unit's layered location, with the boolean argument
false. It takes the maximum across eligible members. The comparison with
the plot limit is unsigned.

## Ordered transitions

* Add clears for CLEAR or USE_REQUEST with append false. APPEND and PREPEND
  both push at the back in this build. A user request then cancels automation,
  which can itself clear the queue and wake the unit. Missing registration
  and a false CheckInsert preserve these earlier effects. CheckInsert edits
  a copy of the request. Shared parameters retain their identity.
* InsertAtEnd reports the numeric operation ID and then reads the queue length.
  Only a single node and the original clear decision trigger activation.
  A local user report follows insertion, including any immediate execution.
* Activate returns on an empty queue or positive timer. Existing OPERATION
  enters Continue without another CanStart. Otherwise a failed start keeps
  the front only if the unit moved and the signed push turn is at least the
  current turn. A successful start selects OPERATION or HOLD before dispatch.
  Skip Turn reports its hash, sets HOLD and requests deletion without spending
  movement. After a pop, delayed death and an empty queue each stop the loop.
* Continue resets steps and ETA, clears the formation path and records its
  location. Each iteration resets done and action, marks evaluation active,
  and attempts Update when either the unit or formation can move. A true
  return exits immediately. Otherwise a live unfinished node can receive
  CheckComplete even when Update was skipped. The loop permits 100 updates.
  Completion calls TimerComplete and finishes movement for the actor. Segment
  end or exhaustion finishes movement in formation member order before the
  segment report. Continue leaves deletion to Activate.
* PopFront calls the handler before deleting. Move To finishes pending
  movement before the common readiness report. Readiness requires local
  ownership, no automation, movement, at most one node and AWAKE or OPERATION.
  Deleting the front deactivates the manager. Deleting the last node clears
  the path before PopFront reports the empty queue. Clear first deactivates,
  drains all nodes, then clears the path again.

## Move To boundary

`MoveTo::MakeRequest` stores the coordinates and copies flags into both the
shared parameter modifiers and the operation flags. Supply a map and owner
visibility for target resolution. Start clears modifier bit `0x10` when an
existing target is hidden from its owner. The operation flags stay unchanged.
CheckComplete compares the unit location to the requested coordinates, while
CalculateTimer compares to the resolved target plot. Supply visibility to any
human for action timers. XP2's ShouldShowMoves always returns false even
after reading the quick-movement setting.

`Manager::update_move` supplies MoveTo::Update at `0x2da4380`. It receives
the live unit, front node and processing data. Include `c6/fortify.hpp` for
the shared ProcessingData definition. The callback must perform actual
movement, placement, combat decisions and resulting state changes when
applicable. Missing Update throws at dispatch. This work does not reconstruct
path search or a full move. Scripts, visibility queries, reports, member
lookups, diplomacy and blocking updates run synchronously. Subscribers must
keep live objects and any borrowed front node valid while in use. The queue
is read again after handler calls that can consume a node. Exceptions stop
without rollback. Archive tracking, transport, logging, turn scheduling,
snapshots and game driver integration remain outside this component.

## Evidence and checks

Linux XP2 Steam build 15296837, SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
The c6-re notes `linux-skip-turn.md`, `linux-unit-operation-manager.md`
and `linux-skip-turn-state-success.md` supplied prior findings. The pinned
module's instructions, relocated Manager and handler slots, InsertMode and
ProcessingData DWARF and the local inventory establish the additional
branches. See [the function records](functions/units.tsv) for entry points
and direct tests. The Update and CheckComplete dispatches in Continue are
at `0x2da1ffe` and `0x2da1e67`. The loop guard uses a signed comparison
at `0x2da1e0d`. TimerComplete dispatches at `0x2da20d0`.

Build the C++ checks and run
`cargo nextest run --locked -E 'test(=skip_turn) | test(=fortify)'`.
Tests use synthetic actors and supplied callbacks. They cover rejections,
ordered reports, shared parameter changes, queue ownership, movement
completion, continuation exits and timer writes. These functions make no
direct random draws. Supplied effects can consume RNG.

An earlier offline check used
`c6-re/evidence/linux/skip-turn-state-execute-3.json`, SHA-256
`fc6f88d9f33173fdc738dba53423dfe0957dffdfc8c6292c64caa54bda98492f`.
For one Move To replacement, nine unit event identities, types and arguments
matched, as did activity, automation, timer, raw moves, formation ID, queue
length, path length and cache coordinates. The check supplied permissive
activation inputs and a path of matching length. It did not check path
contents, predicate inputs, all subscribers or notification aftermath.
This batch ran neither that comparison nor a live engine.
