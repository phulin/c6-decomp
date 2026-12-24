# Unit operation queues, Skip Turn and Move To

Invalid players and missing units stop there.
For a resolved actor, `Manager::Execute` is a shortcut. Calling it without
arguments delivers a parameter-free Skip Turn with USE_REQUEST and both flags
false. Both paths call Add, process pending diplomacy, then update the owner's
end-turn blocking state even if insertion or activation failed. The local
`Result` describes the last branch taken. The original message returns void.

The event hashes are separate. Roster units use the live disabled-operation list before
the script check. Move To then checks the movement flag and domain and reads
the current unit definition for spy and trade-route restrictions. Entry capture
also skips spies using their current definitions. Skip Turn queries the formation at the unit's
layered location with the boolean argument false. The count is the
maximum across eligible members.

## Ordered transitions

* Add clears for CLEAR or USE_REQUEST with append false. Missing registration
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

## Move To request

`MoveTo::MakeRequest` stores the coordinates and copies flags into both the
shared parameter modifiers and the operation flags. Start clears modifier bit `0x10` when an
existing target is hidden from its owner. The operation flags stay unchanged.
CheckComplete compares the unit location to the requested coordinates, while
CalculateTimer compares to the resolved target plot. XP2's ShouldShowMoves always returns false even
after reading the quick-movement setting.

## Move To execution

The final stop in Update counts friendly
units against the actor alone. Skip Turn and path search use the formation
maximum.

* `MoveTo::Update` collects formation members for current-turn orders, then
  clears and wakes each other unit. Current-turn orders and orders with
  modifier 0x10 can enter the target, tutorial and attack checks. A tutorial
  result of one interrupts Continue. The attack output can preserve an
  otherwise invalid location. Overfull or illegal final stops can send the
  actor back to its last valid location.
* `TestMoveTo` validates the destination, with separate air and visibility
  branches. The finder
  owns the working chain until the next request. A refused host gate
  can leave the previous chain available even when generation fails.
* The const overloads at `0x2948ce0` and `0x2948a30` preview movement
  without updating the operation cache. They use the same finder and
  placement checks.
  For land search, `0x2948b90` copies the reverse chain and visibility flags
  to a caller-provided path, leaving its location field alone. Without
  a path output it reads turns from the last working node. The mutable
  plot overload at `0x21a3bc0` returns zero for null.
* Mutable `GeneratePath` stores the destination and copies the chain in reverse,
  even on failure. It adds flag 0x100 before the formation has moved and
  0x2000 for mixed naval groups with domain 2 or 4 members. The next step
  is the penultimate result. The last entry is the origin. Flags mark the
  first unseen step, the preceding intermediate plot and an unseen final
  target. During evaluation the cache can suppress a repeated failure or
  retry to a revealed target or turn-one endpoint.
* The executor fills in the live
  formation budget. Attack-capable formations bypass the edge ZOC minimum. After placement `IsInZOC` checks the new location
  with no exception, including for formations that bypassed the minimum.
  A later-turn step or an unaffordable step after the first move returns
  -1. A successful first move can overspend.
* Placement visits members in order until a result differs from one.
* The existing
  `report_move` follows the typed movement report. Live sight and improvement
  managers take precedence over the corresponding callbacks. The operation `aftermath` runs before any bound
  city, siege and placement rules.
* After placement succeeds, eligible formations inspect occupants in reverse
  order before expenditure. The capture query uses the civilian's location,
  default unit type, false and an empty city ID. The loss notification uses
  the requested destination, while religious effects use the formation's
  current location. Paired children move after expenditure. Attributes,
  attention, ZOC, pending completion and path consumption follow.
* The first normal movement result sets ETA. A positive value marks
  action, zero marks done and a negative value ends the segment. The
  manager then handles completion, timing, events and deletion.

The best-defender query uses no designated defender, the
formation owner, no attacker and flags 0x101.

## Evidence

Linux XP2 Steam build 15296837, SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`. The pinned
module's instructions, relocated Manager and handler slots, InsertMode and
ProcessingData DWARF and the local inventory establish the additional
branches. The Update and CheckComplete dispatches in Continue are
at `0x2da1ffe` and `0x2da1e67`. The loop guard uses a signed comparison
at `0x2da1e0d`. TimerComplete dispatches at `0x2da20d0`.

For one Move To replacement, nine unit event identities, types and arguments
matched, as did activity, automation, timer, raw moves, formation ID, queue
length, path length and cache coordinates.

## Recorded adjacent move

I checked the operation and movement branches against the pinned XP2
module and the local inventory dispatch at `0x2da1ffe`. The Manager slots
at offsets 0x70 and 0xc8 used at `0x2da4415` and `0x2da442c` resolve to
Clear and SetActivityType. The placement call at `0x2947ac9` precedes
expenditure at `0x2947e33`. Additional local references are
`c6-re/docs/linux-movement-expenditure.md`,
`c6-re/docs/linux-move-to-native-contract.md` and
`c6-re/evidence/linux/formation-move-to-source.json`.

The observer's
`observations.jsonl` SHA-256 was
`c71dcf5483c0ae3fbd947c2604d3b8dde4211bbf1fe8f7737f4388a6c5e9cefe`.
The `trace/events.jsonl` SHA-256 was
`6b4f0f66ab2be10754c9cda1e449830942359f6922f81d9e22156ceeaef88945`.

A Move To replacement for one builder moved the actor and formation
from (81,58) to (80,57) and spent the final 256 Q8 units. **23 final
fields matched** across the actor and formation. They covered both
locations and balances, activity, fortification, timer, completion,
healing eligibility, attention, queue length, domain, embark state,
embark ability, attack, ranged, capture, moved, ZOC entry, ZOC immunity,
evaluation, path length and cache location. The nine filtered unit
identity reports matched in order by type and integer arguments.

I repeated the offline comparison with the computed path. The same 23
fields and nine filtered reports matched. The final marker captures an empty cache
after consumption. It cannot verify the original working chain, search
order, occupancy changes, other report families, Lua, visibility changes,
full game state or RNG.
