# Linux XP2 player state and manager access

The [function records](functions/player_views.tsv) link the native addresses
to direct tests. The existing [initializer](initialization.md) owns each
player. Allocation sets the ID before creating components. The constructor
at `0x2b2c900` passes the ID to its stored field at `0x2b2c980`. This
observation covers the ID assignment only.

## Ownership

Each player owns its dynamic properties and a shared handle to its modifier
object. Changing the handle releases the previous one. Copies returned by
the getter can outlive the player. The registered components belong to
the corresponding slot in `components::PlayerManager`. Teardown visits the
second component array before the first, in reverse order within each
array. The slot can then be reused. The simulator omits the native archive
and synchronization bookkeeping on property edits.

## Live managers

Keep one `city_transfer::Roster` alive for each active player. Its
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

The supplied Linux research in `native/linux/domain_metadata.c`,
`native/linux/unit_movement_query_fixture.c` and
`tools/linux/small_fixture_metadata.py` identifies the city, district,
unit, diplomacy and influence views. The pinned XP2 disassembly confirms
the paired loads, shared ownership, component release order and yield
dispatch. The synthetic initialization and city-transfer tests check
aliasing, lifetime, lookup misses, signed Q8 arithmetic and RNG counters.
They supply the manager bindings and rules. No live engine comparison
was run for this set.
