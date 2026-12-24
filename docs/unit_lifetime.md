# Unit destruction on Linux XP2

The [function records](functions/unit_lifetime.tsv) cover 25 directly tested
addresses. The combat function at 0x26af300 also runs against the
[starting roster](starting_grants.md). The player
destruction functions remain in [founding](functions/found_city.tsv).

The [formation and trade records](functions/formation_trade_state.tsv)
cover 46 additional unit, formation and movement addresses and 31 trade
addresses.

## Construction and destruction

The pinned XP2 recycled container calls the same constructor at
`0x2baa60f` for automatic allocation and `0x2baa8ba` for a requested
free slot. An occupied slot retains its existing instance. This also
applies to [unit stream](unit_stream.md) and archive restoration.

The three constructors at `0x2c1c180`, `0x2c128b0` and `0x2c24f10` run
before `InitializeUnit` or `ResetUnit`. The coordinates
start invalid. The base definition pointer starts null even though the raw
type index is zero.
Gameplay initialization sets the controller to the invalid ID and resolves
the domain.

The local research in `c6-re/docs/linux-unit-archive.md`,
`linux-load-archive-postlude.md` and `evidence/linux/unit-archive-schema.json`
identifies the ten base fields, six common fields and 57 concrete fields.
Hero has no registered index. At `0x2c25a84` through `0x2c25b13` the
constructor binds archaeology, espionage, experience, Great Person, trade,
religion, rock band and hero, in that order. The archive receives its formation callback, priority one and
the full payload delta union flag. The callback only looks up the live
formation by slot. Both a missing formation and a stale generation
retain the serialized key for the next write.

Ordinary removal calls the destructor before unlinking the unit at
`0x2baa937`. Clearing a roster uses the same release path.
The queue, operation flags and sight entries are released before archaeology
disconnects, while both roster nodes remain live. Archive identity is released
last. Release those at the removal
boundary. C++ member destruction handles the remaining storage at erasure.

## Manager

Each starting unit owns its operations and combat health. Creation sets the
health owner, ID and melee strength. The health, operations and trade views expose the same XP2
delayed-death flag. Player destruction updates all three before signaling.

* For explicit requests use the
  pointer overload, which returns false for a null unit.
* A true result invalidates the unit, movement, health and operation
  references and can destroy a formation. The end-turn loop at 0x2ba8316 calls `World::Destroy` directly
  for the units it collected. It bypasses the manager's preliminary work.

## Overstacking scan

`Processor::DoOverstackedCheck` at `0x2b5c3d0` returns immediately for
a human. For other players it snapshots unit IDs, finds each again by
slot, reads the unit's fortification and inspects its current map layer.
The comparison at `0x2b5c51c` skips the count when `CanShareLocation`
returns false. The stock XP2 function at `0x2c43290` always returns false.
This leaves the unit-limit and fortification comparison unreachable,
including its early exit via `ValidateRange`. Even a crowded stack stays
in place. Each found unit reaches `DoDelayedDeath` through manager slot
+0x80, confirmed by the ELF relocation at `0x3ab31c0`.

Inspection of the pinned library
found no direct call or dynamic relocation to this exported processor
function. The player activation path instead dispatches [forced rebase](improvement_capture.md). The [records](functions/placement_rules.tsv)
are based on static inspection.

## Creation with coordinates

`Manager::Create` follows Player::Units::Create at 0x2ba5450. It calls the
roster allocator first. Only a returned unit reaches scalar placement at
0x2ba547c, always with options 1 and validation flags 0. XP2 ignores the
optional placement parameters. Rejection calls World::Destroy directly
at 0x2ba548b and returns null. The allocator serial, peak count and prior
creation signals survive. The InitUnit path
at 0x26aefa0 retains a rejected unit in the roster. Both paths use
the starting grants code's limited initialization parameters and
placement effects.

## Ordering

The pinned library's debug symbols give boolean results for Kill,
DestroyUnit and DoDelayedDeath. Kill jumps to virtual slot 0x70 and the
stock DestroyUnit ignores the player argument. It checks all six adjacent
plots on the unit's layer in direction and occupant order. A formation
already marked as having moved into a zone of control is tested again at
its own location and reports even an unchanged true value.

DestroyUnit copies the children before recursion. Child IDs resolve
through the dying unit's owner. Each found child receives Kill with
delay and player -1, including when the parent is destroyed immediately.
Each unit unlinks itself before checking siege. Missing children leave
their links untouched. Only after these steps does an already delayed
unit skip a repeated delayed request. Immediate destruction always
continues to the player roster.

The siege visitor checks other players' city plots at distances one
through three. Protection prevents siege and a matching defender
forces it. Otherwise all passable adjacent plots must qualify as enemy
or controlled, unless a surface unit with the ability and a hostile owner
forces siege first. A gap does not stop the remaining ability checks.
A change writes the shared district state before event 0xfbada2c8.

Delayed destruction marks the unit, detaches a grouped member into a
separate formation and removes placement. Immediate disposal also removes
formation membership, frees an empty formation and removes a human unit
from notification 0x2ba6e111 before erasing it. Removing the last listed
unit leaves the old notification target intact.

Removal at 0x2baa8e0 and 0x2b05730
pushes the slot onto the head of the free list. Allocation at 0x2baa4f0
and 0x2b053a0 increments an independent high word before combining it with
the selected slot. Unit iteration uses slot order. The underlying lookup
at 0x2baa650 excludes 0xffffffff, then uses only the low word. A stale ID
can resolve to a replacement. Explicit slot reservation also records gaps in a
sparse roster.

## Restoring component links

The movement roster owns each formation's ID, owner, location, member IDs
and evaluation flag. An operation view refers to this same location and
flag. The logical archive IDs use component type 44 for a formation and
type 1 for a unit. The slot is occupied before the callback
runs. A loaded formation reattaches existing members and skips missing
ones. A loaded unit looks up its formation by slot and clears a missing
link. Neither load path recomputes movement.

## Evidence

Disassembly and debug information come from the pinned Linux XP2 library
with SHA-256 prefix a0b6611f45ed28fa. The formation checks also use the
initialization and turn context in `formation-live-initialization.json`
and `formation-upkeep.json` under `c6-re/evidence/linux`. The local inventory
identifies the direct call edges and the siege visitor at 0x2be1ff0. Settlers 65536 and
196610 and their formations disappear. Warrior 131073 remains in slot 1
with formation 131073. The capture includes
other work and does not isolate the calls or their RNG use.

## Movement and charge definitions

The [three definition getters](functions/hotseat_units.tsv) read signed
32-bit fields. The terrain rule calls the movement getter at `0x2bed651`
and initialization reads build charges at `0x2c26ec8`. The base movement
query ends at `0x2c27a81`. See `c6-re/docs/linux-unit-placement.md`,
`linux-unit-restore-movement.md` and `linux-move-to-native-contract.md`.
