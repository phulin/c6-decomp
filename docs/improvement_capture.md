# Improvement capture at player activation

Bind `GameCore::Player::TurnManager::improvements` to a player's ordered plot list,
definitions, ground occupants and paired aircraft. Supply a war query and
keep the plot list stable through the call. Reads use the current layer-zero
order. Preserve the same unit and plot objects during rebase and kill calls.
The two builder writes update the local site and can call the host to
apply territorial, map and yield changes. The host retains responsibility
for updating the player lists after ownership changes.

The early player city call dispatches a visibility reset. This reset and
the player Heroes turn call immediately return in the pinned Linux XP2
build. The later capture pass at `0x2beb930` follows forced unit rebase
and precedes actual city activation. It checks the captured improvement's
outside-territory and capturable flags before checking occupation.
The major-only check applies to the player who owns the improvement.
The enemy must be a living combat unit. The new owner is then the last
living ground unit's owner, even if that unit is a civilian.

Forced rebase at `0x2bef9a0` visits complete air districts with cities
first, then improvements with air slots. Pillage or enemy occupation suffices.
The later capture pass has its own rebase check before the owning-city check.
At both sites the improvement ID includes the improvement owner, type
`0x46` and the plot index. XP2 skips rebase when this ID equals its own
pairing parent. A missing parent returns the invalid ID and permits rebase.

The object pairing manager keeps the child list in insertion order and
looks up the parent by the full child key. Move removes the old pairing
before attempting the new one. Moving to the invalid key detaches the
child and returns false. Rebase takes a snapshot of the child list before
any placement changes. Only unit records enter the forced rebase call. A failed rebase
notifies the unit owner and requests delayed death with no killer. A
resolved owning city prevents replacement. Otherwise a valid occupant
causes removal followed by restoration under the new owner.

Evidence comes from the Linux player turn stage notes, the pinned XP2
instructions and the unit manager vtable entries for TryReBase and Kill.
The [tests](../tests/GameCore/ObjectPairing/Manager.cpp) use synthetic plot and unit
records. No live capture or engine comparisons cover this path.

## Rebase and relocation

[Rebase](../include/GameCore/Unit/Rebase.hpp) borrows the capture manager, the
[unit container](../include/GameCore/Game/StartingGrants.hpp) and its layer-zero
counts. Use one player's districts and units in their native list order.
When using separate capture plot rosters, keep those lists in sync with
the unit container. The aircraft's turn unit and operation manager must
share the same movement and operations objects. Give the manager its live
formation, path cache, map, movement services and owner visibility query.

* For live units, construct `ImprovementCapture` with the map and
  `GameCore::Unit::Manager::pairings`, then call `BindUnits(manager)`.
  The lifetime and rebase managers now use the same `ObjectPairing`.
  Occupation reads layer zero directly for each query, including after
  placement. A failed rebase notifies the owner before the manager detaches
  the child and requests delayed death. The unit stays in the roster.
* `BindCapture` installs the unit lookup and rebase callbacks for the
  forced pass. Supply the notification handler. Unbound captures still
  require the ground roster and kill handler.
* `BindChildren` connects the paired-child lookup and the out-of-range
  interceptor call from Move To.
* `BindAirPlacement` installs the deployed aircraft branch of placement
  on the supplied movement services. Use this binding for aircraft only.
  For mixed units the host can dispatch to `SetAirUnit` for aircraft and
  the appropriate placement function for other domains. With `BindUnits`,
  this also binds live grants and uses their validation when no validator
  was supplied. Custom movement filters require a movement validator.
  Keep the same map, occupancy, counts and roster throughout.
* Keep these borrowed bindings and the list entries stable during calls.
  Supply `end_plot` and the existing sight, move report, improvement,
  fortification and aftermath callbacks. Placement updates the layer
  grid, the ground roster and counts, the formation, both unit positions
  and the end-turn plot before reporting movement.

Search at `0x2bee230` appends to the caller's list. Districts and carriers
precede visible improvements, which follow map ring order. The range
is twice maximum movement. Repeated plots survive. A current parent
bypasses the capacity comparison. An aircraft can return to its current
coordinates only while intercepting. Two argument choices in this build
are easy to miss. The district call at `0x2bee3c5` checks occupation at
the **origin**. The improvement visitor at `0x2beee6c` passes the
**improvement type** to the player's plot occupation query.

`TryReBase` at `0x26b04a0` tries only the first entry. The manager's
virtual call resolves to `ReBaseUnit` at `0x26b05c0`. It searches the
destination again in district, layer-zero unit and improvement order.
The direct placement path omits several search filters, including
improvement pillage. It accepts an existing carrier parent even with
zero air slots. After moving the pairing, the operation manager sets
the heal activity, then the unit gains its full maximum movement on top
of any remaining balance. The formation restores its state before
Move To with flags `0x800`. Finishing moves and optional notification
at the origin follow even if movement fails. There is no direct RNG call.

The [direct checks](../tests/GameCore/Unit/Rebase.cpp) use synthetic data. Evidence
includes the Linux object pairing notes in `c6-re/docs/linux-object-pairing.md`,
the pinned Linux XP2 instructions and ELF relocations at
`0x3ab3230` and `0x3aff948` for the rebase and activity calls. No live
or archived aircraft comparison was available. The simulation requires
a nonnegative search radius and valid definitions, skips missing
district cities and assumes consistent player ownership. On-map aircraft
use [shared placement](starting_grants.md#placement-and-roster-queries).
Option 8 on a deferred move reads the parent from the supplied grants
query or the live pairing manager. The test checks the parent and movement
completion before the visibility loss report. Map validation, movement
cost, visibility and plot-entry subscribers still require bindings.

The activation case in [placement rules](../tests/GameCore/Rules/Placement/Instance.cpp)
uses a synthetic district, a ground occupant and an alternate improvement.
It exercises terrain rejection before placement, repeat activation,
a successful forced move before unit restoration and a subsequent failed
rebase. It checks map membership, pairing, reporting order and both RNG
streams. The test supplies visibility, war, movement costs and turn effects.
The occupation reads follow `0x2bee850` and `0x2b1d270`, and the loss
sequence follows `0x2bef760` in the pinned module.
