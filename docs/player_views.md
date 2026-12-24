# Linux XP2 player state and manager access

The [initializer](initialization.md) owns each player.
See the [lifetime records](functions/player_lifetime.tsv) for the separate
construction, reset and destruction paths.

## Ownership

Each player owns its dynamic properties and a shared handle to its modifier
object. Changing the handle releases the previous one. Copies returned by
the getter can outlive the player. Teardown visits the
second component array before the first, in reverse order within each
array. The slot can then be reused.

## Allocation and teardown

The player table keeps stable addresses. `AllocateInstance` constructs a
player before publishing its ID in the manager tables. The slot starts
with simultaneous turns enabled. Activation flags and update counters
belong to the processor and may already have been restored. The player's
event manager receives its owner at construction. Its listeners connect
later, when the game calls `InitializeListeners`.

XP2 creates and destroys these managers in the same
order, including scoring between resources and stats.

A [game stream](game_stream.md) restart uninitializes and deallocates
players before reinitializing the manager. Research, culture, treasury
and formations can live in a separate starting grant roster across that
boundary. Bound statistics, envoy, quest and loyalty managers also
participate in startup and teardown.

### Player units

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
stream is untouched. Reset has no native failure branch.

## Live managers

* The city container comes from the founding world. The improvement
  view uses the turn manager's capture component.
* Cultural identity comes from the transfer world's current pressure
  context, including inactive players. Reacquire the pointer after a
  roster refresh because the owner can move between those vectors.
* City and trade lookups leave
  the player tables unchanged when the owner is absent.
  For minor bonuses supply the base leader collection and XP2 mappings
  from leader hash to bonus name and from name to collection index.

## Yield rates

`GetYieldRate` accepts a collection index or type hash.
It returns the current signed Q8 yield for culture, gold, science or faith
and zero for other types. `ChangeYieldRate` accepts the index directly
and converts the signed whole amount with a 32-bit left shift by eight.
The native assignment is at `0x1fcdc10`. Unsupported changes do nothing.

## Evidence

The unit array order comes from `c6-re/docs/linux-player-units.md`.
The XP2 constructor at `0x2ba2f90` names each field. The teardown calls
at `0x2ba40d7` and `0x2ba42cf` distinguish uninitialization from container
destruction. The clear sequence at `0x2ba4510` skips the flag vector read
by `IsBuildDisabled` at `0x285fa00`.

The pinned XP2 disassembly confirms
the paired loads, shared ownership, component release order and yield
dispatch. The same binary shows the reset order and post-clear scratch
read at `0x2b3101c`, the improvement index assignment at `0x2b351a0`
and the project index assignment at `0x2b4e0d0`.
