# Linux XP2 player state and manager access

The [function records](functions/player_views.tsv) link the native addresses
to direct tests. The [initializer](initialization.md) owns each player.
See the [lifetime records](functions/player_lifetime.tsv) for the separate
construction, reset and destruction paths.

## Ownership

Each player owns its dynamic properties and a shared handle to its modifier
object. Changing the handle releases the previous one. Copies returned by
the getter can outlive the player. The registered components belong to
the corresponding slot in `Simulation::Components::PlayerManager`. Teardown visits the
second component array before the first, in reverse order within each
array. The slot can then be reused. The simulator omits the native archive
and synchronization bookkeeping on property edits.

## Allocation and teardown

The player table keeps stable addresses. `AllocateInstance` constructs a
player before publishing its ID in the manager tables. The slot starts
with simultaneous turns enabled. Activation flags and update counters
belong to the processor and may already have been restored. The player's
event manager receives its owner at construction. Its listeners connect
later, when the game calls `InitializeListeners`.

Bind borrowed managers in `PlayerLifecycle::construct` using the player
reference passed to the callback. `GetPlayer` cannot see the new player
at this point. XP2 creates and destroys these managers in the same
order, including scoring between resources and stats. The simulator
owns the event manager directly. Registered components are created
after publication and released last. The modifier handle is dropped
before `PlayerLifecycle::destroy` runs. Validation logging is omitted.

A [game stream](game_stream.md) restart uninitializes and deallocates
players before reinitializing the manager. Research, culture, treasury
and formations can live in a separate starting grant roster across that
boundary. Player startup rebinds the owner and resets research, policies
and balances. Bound statistics, envoy, quest and loyalty managers also
participate in startup and teardown.

### Player units

Bind `GrantPlayer::unit_manager` before player allocation or in the units
step of `PlayerLifecycle::construct`. Keep the manager and its backing
stores alive through the units step of `PlayerLifecycle::destroy`. Supply
`UnitManager::rules` for automatic initialization and reset. The rules
borrow the era configuration, production rates and civilization traits.
The training and promotion definitions must have matching collection
order. The simulator rejects a manager attached to another roster and
refuses to construct over live unit slots.

The constructor initializes the unit fields in all three stores. Both
formation prerequisite arrays start at -1. An ordinary reset preserves
the common prefix of production multipliers and extra copies, while
clearing build-disabled flags. It also keeps the album sales modifier.

`Uninitialize` invalidates the archive ID before releasing units in slot
order. It clears production entries, charge and class arrays, passes,
promotion offers, fuel demand and base promotions. The parent, disabled
flags, build map, district grants, unlimited choices and scalar modifiers
survive. Reinitializing the same manager restores default multipliers and
copy counts. Slots reuse blocks of eight, starting again at slot zero.

The destructor calls `Uninitialize` even after normal shutdown, releases
the retained tables and destroys the recycled slot container. A fresh
construction resets the album sales modifier. With no manager or callback
the grant roster still releases unit objects and movement entries. The
map owns tile occupancy separately.

## Resetting an existing player

`Player::Reset` at `0x2b30ef0` keeps the player initialized, along with
the archive ID, subscriptions, starting location, capital project, agendas,
properties, event damage modifiers, emissions reductions and extra pillage
rewards. It clears life and participation flags without refreshing cached
rosters or writing configuration. Discovery arrays use the current unit,
feature and continent counts. Manager resets run next, followed by the
permission lists, chop behaviors and terrain array. Project and hut lists
use the current definition counts even during teardown.

Diplomacy reads the scratch flag after `SharedClears` clears it. With a
live diplomacy state, reset therefore draws 64 first impressions from
gameplay RNG, including for a player previously marked scratch. The map
stream is untouched. Reset has no native failure branch. The simulator
rejects an unbound player before editing any state.

Supply `PlayerLifecycle::reset` for managers needing additional world
data, including city, district and unit rules, religion, espionage,
villages and improvements. Without bound unit rules or a reset callback,
only the unit container is cleared for that step. Other calls use live
bindings when available, falling back to the callback. The registered
bonuses and governor components receive `ResetPlayer`. The name, scoring
and Congress managers have no reset call in this sequence. Built-in
strategy and excluded manager categories are omitted.

## Live managers

Keep one `Simulation::CityTransfer::Roster` alive for each active player. Its
constructor attaches it to the player and its destructor removes that
binding. The roster borrows the transfer world, owner and starting grants.
Keep these alive throughout the roster's lifetime. Manager getters and
editors borrow the same underlying objects.

* The city container comes from the founding world. Unit queries use
  `GrantPlayer` and formations use its movement state. Supply the player's
  district production manager in `Player::districts`. The improvement
  view uses the turn manager's capture component.
* Cultural identity comes from the transfer world's current pressure
  context, including inactive players. Reacquire the pointer after a
  roster refresh because the owner can move between those vectors.
* The turn manager supplies eras and the current `PlayerUpkeep` bindings.
  Bind upkeep to the owner's starting techs, culture, treasury and religion.
  Those four components can also be queried before attaching upkeep.
  Training statistics supply the fallback if upkeep lacks a stats pointer.
* Missing optional components return null. City and trade lookups leave
  the player tables unchanged when the owner is absent. Visibility and
  Congress queries take the game's existing managers and use the player ID.
  For minor bonuses supply the base leader collection and XP2 mappings
  from leader hash to bonus name and from name to collection index.

## Yield rates

Use the initialized definitions with unique yield hashes and dense
collection indices. `GetYieldRate` accepts a collection index or type hash.
It returns the current signed Q8 yield for culture, gold, science or faith
and zero for other types. `ChangeYieldRate` accepts the index directly
and converts the signed whole amount with a 32-bit left shift by eight.
The native assignment is at `0x1fcdc10`. Unsupported changes do nothing.
Bind upkeep for those four rates and include its faith inputs for faith
queries and changes. Reports go through the existing component observers.

## Evidence

The unit array order comes from `c6-re/docs/linux-player-units.md`.
The XP2 constructor at `0x2ba2f90` names each field. The teardown calls
at `0x2ba40d7` and `0x2ba42cf` distinguish uninitialization from container
destruction. The clear sequence at `0x2ba4510` skips the flag vector read
by `IsBuildDisabled` at `0x285fa00`. The starting grant tests cover direct
teardown, reinitialization, player reuse and unchanged RNG counters.

The supplied Linux research in `native/linux/domain_metadata.c`,
`native/linux/unit_movement_query_fixture.c` and
`tools/linux/small_fixture_metadata.py` identifies the city, district,
unit, diplomacy and influence views. The pinned XP2 disassembly confirms
the paired loads, shared ownership, component release order and yield
dispatch. The same binary shows the reset order and post-clear scratch
read at `0x2b3101c`, the improvement index assignment at `0x2b351a0`
and the project index assignment at `0x2b4e0d0`. The synthetic
initialization and city-transfer tests check
aliasing, lifetime, lookup misses, signed Q8 arithmetic and RNG counters.
They supply the manager bindings and rules. No live engine comparison
was run for this set.
