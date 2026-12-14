# Unit destruction on Linux XP2

The [function records](functions/unit_lifetime.tsv) cover 25 directly tested
addresses. The combat function at 0x26af300 also runs against the
[starting roster](starting_grants.md). The player
destruction functions remain in [founding](functions/found_city.tsv).

The [formation and trade records](functions/formation_trade_state.tsv)
cover 46 additional unit, formation and movement addresses and 31 trade
addresses. The formation checks use the same grants and movement stores
as creation, placement, group orders and destruction.

## Construction and destruction

The pinned XP2 recycled container calls the same constructor at
`0x2baa60f` for automatic allocation and `0x2baa8ba` for a requested
free slot. An occupied slot retains its existing instance. This also
applies to [unit stream](unit_stream.md) and archive restoration.

The three constructors at `0x2c1c180`, `0x2c128b0` and `0x2c24f10` run
before `InitializeUnit` or `ResetUnit`. The wrapper constructors zero the
domain, automation, controller, attacks and military rank. The coordinates
start invalid. The base definition pointer starts null even though the raw
type index is zero. The simulator reserves the owner and full key when
allocating its two views and represents an unbound definition with −1.
Gameplay initialization sets the controller to the invalid ID and resolves
the domain. A stream load resolves the domain only after archive registration.

The local research in `c6-re/docs/linux-unit-archive.md`,
`linux-load-archive-postlude.md` and `evidence/linux/unit-archive-schema.json`
identifies the ten base fields, six common fields and 57 concrete fields.
Hero has no registered index. At `0x2c25a84` through `0x2c25b13` the
constructor binds archaeology, espionage, experience, Great Person, trade,
religion, rock band and hero, in that order. Bind `construct_component`
for external espionage and rock band stores and `experience` for a live
promotion view. Keep these bindings stable by unit address through a
stream rekey. The separate `component` hook handles gameplay initialization
and reset. The archive receives its formation callback, priority one and
the full payload delta union flag. Supply decoded formation changes to
`unit.archive.formation_changed`. The callback only looks up the live
formation by slot. Both a missing formation and a stale generation
retain the serialized key for the next write. Use `AssignFormation`
to update both views on an explicit assignment. Host registration, dirty history and synchronization remain external.

Ordinary removal calls the destructor before unlinking the unit at
`0x2baa937`. Clearing a roster uses the same release path. Set
`StartingGrants::unit_validation` to a live `UnitValidation` to bind the
game effects pool and log priority. After the modifier cache is cleared,
priorities of three or higher check each live object in pool order against
the dying unit by pointer. The first match warns once. Each match reaches
the supplied reference logger. Neither callback may mutate the pool.
The queue, operation flags and sight entries are released before archaeology
disconnects, while both roster nodes remain live. Archive identity is released
last. The host owns separate component views. Release those at the removal
boundary. C++ member destruction handles the remaining storage at erasure.

The [constructor and validation checks](../tests/c6/initialization/unit_stream.cpp) and
[formation and removal checks](../tests/c6/unit_lifetime/unit_lifetime.cpp) are synthetic.
They check callback order, occupied and missing slots, restoration and
unchanged gameplay and map RNG. No live comparison isolates these calls.

## Binding the manager

Construct one `unit_lifetime::Manager` per game with the same
`found_city::World` used for settlement and builder actions. Provide map
geometry, indexed plots, layer occupants, roster and formation locations.
The grant player table supplies the valid players for unit lookup. Each
starting unit owns its operations and combat health. Creation sets the
health owner, ID and melee strength. Other combat modifiers still need
resolved inputs. The health, operations and trade views expose the same XP2
delayed-death flag. Player destruction updates all three before signaling.
Keep them in sync when importing state.

* Forward `HealthEffects::Kill` to `manager.Kill(health, delay, player)`.
  Pass the live roster's health record. For explicit requests use the
  pointer overload, which returns false for a null unit.
* Use `manager.DoDelayedDeath(unit)` at a supplied processing boundary.
  A true result invalidates the unit, movement, health and operation
  references and can destroy a formation. Release borrowed handles before
  cleanup. The end-turn loop at 0x2ba8316 calls `World::Destroy` directly
  for the units it collected. It bypasses the manager's preliminary work.
* Bind `world.find_promotion` to the [unit activation](unit_activation.md)
  lookup for human players. A missing lookup means no notification.
  Register pairings in the manager. Keep unit child links acyclic and
  preserve active objects and occupant traversals in callbacks.
* Supply `in_zoc` for flagged adjacent formations. Populate `districts`
  by plot index for each valid city-center district, borrowing the
  corresponding `TurnDistrict` and supplying its city key and protection.
  Supply `best_defender` for the district location with attacker -1,
  owner as opponent, null unit and flags 1. Bind `enemy_or_zoc`,
  `auto_siege` (the unit ability ABILITY_AUTO_SIEGE) and `at_war`
  to current state. Pairing and siege report subscribers are optional.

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

Pass the same map, player roster and unit manager as the placement rules.
This is an explicit cleanup boundary. Inspection of the pinned library
found no direct call or dynamic relocation to this exported processor
function. The player activation path instead dispatches [forced rebase](improvement_capture.md).
The [tests](../tests/c6/found_city/placement_rules.cpp) use synthetic units on the live
map and check human exclusion, adjacent erasures, surviving stacks, reports
and unchanged gameplay and map RNG. The [records](functions/placement_rules.tsv)
are based on static inspection. No engine comparison covers this scan.

## Creation with coordinates

`Manager::Create` follows Player::Units::Create at 0x2ba5450. It calls the
roster allocator first. Only a returned unit reaches scalar placement at
0x2ba547c, always with options 1 and validation flags 0. XP2 ignores the
optional placement parameters. Rejection calls World::Destroy directly
at 0x2ba548b and returns null. The allocator serial, peak count and prior
creation signals survive. A synthetic spy rejected outside a district
also keeps its name use count and one gameplay draw. The InitUnit path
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

The grants code models the slot behavior of unit and formation containers
without implementing their allocators. Removal at 0x2baa8e0 and 0x2b05730
pushes the slot onto the head of the free list. Allocation at 0x2baa4f0
and 0x2b053a0 increments an independent high word before combining it with
the selected slot. Unit iteration uses slot order. The underlying lookup
at 0x2baa650 excludes 0xffffffff, then uses only the low word. A stale ID
can resolve to a replacement. Use the grant creation and destruction paths
to maintain free lists. Explicit slot reservation also records gaps in a
sparse roster. Allocator failure and full capacity remain outside the tests.

## Restoring component links

The movement roster owns each formation's ID, owner, location, member IDs
and evaluation flag. An operation view refers to this same location and
flag. The logical archive IDs use component type 44 for a formation and
type 1 for a unit. Supply decoded fields matching the archive identity
to the manager's load callback. The slot is occupied before the callback
runs. A loaded formation reattaches existing members and skips missing
ones. A loaded unit looks up its formation by slot and clears a missing
link. Neither load path recomputes movement. Binary serialization and
synchronization remain external.

## Movement queries

Bind `PathInputs::test_move` to the actor's const
`MoveExecution::TestMoveTo` and supply attack eligibility or use the
resolved movement flag. The caller provides owner visibility, terrain
edges by plot index and the route manager. `GetMoveToPath` keeps the
destination first in the output but processes river crossings and portal
sources from the starting plot forward. An invalid destination clears
the crossings and preserves the previous nodes. A missing actor clears
both outputs. Tests cover injected search results and a live two-layer search
using the grant roster. They check the river and portal annotations and
preservation of the operation cache.

## Evidence and limits

Disassembly and debug information come from the pinned Linux XP2 library
with SHA-256 prefix a0b6611f45ed28fa. The formation checks also use the
initialization and turn context in `formation-live-initialization.json`
and `formation-upkeep.json` under `c6-re/evidence/linux`. The local inventory
identifies the direct call edges and the siege visitor at 0x2be1ff0. The [founding
test](../tests/c6/found_city/found_city.cpp) checks the owner 0 roster against the
before and after component lists in
`c6-re/artifacts/linux-second-city/native-1/action`. Settlers 65536 and
196610 and their formations disappear. Warrior 131073 remains in slot 1
with formation 131073. The test supplies the boundary and checks that
the cleanup itself leaves gameplay RNG unchanged. The capture includes
other work and does not isolate the calls or their RNG use.

The [direct checks](../tests/c6/unit_lifetime/unit_lifetime.cpp) use synthetic inputs.
There was no live engine comparison. Automatic scheduling, general sight
and placement subscribers, former group reports, notification discovery,
and draws inside supplied effects remain external.
