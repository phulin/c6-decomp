# City instance state on Linux XP2

The [function records](functions/city_state.tsv) cover the component getters,
identity, modifiers and yield lists on the [founding record](found_city.md).
[Startup and lookup records](functions/city_startup.tsv) cover component
initialization, founding hooks, callbacks and player and plot queries.

## Ownership and initialization

The Linux component getters return addresses inside the city. A reference
obtained before placement continues to read the same object afterwards.
Keep the owning record and player religion at stable addresses. The queue,
buildings, population, food, citizens and religion are the ones used by
founding and [activation](city_turn.md). Culture, combat and power live on
the turn state. The district view follows the queue's production binding
and the plot district list. A resolved center district requires the roster.
The resources view reads local counts and bonuses from the city's bound
yield data. The gold component borrows the record and initialized yields.
The local trade component tracks its key, plot and continent. Supply route
data and synchronize the separate global trade manager externally.

Creation at `0x2a58e10` assigns the component ID after updating the peak
city count. The full unsigned ID is preserved in the high word of the
archive key. The low word holds the signed 16-bit owner and city tag 2.
The setter assumes the same owner as the borrowed player religion and a
matching roster slot. It does not migrate a record between players.

The base `IInstance::Initialize` at `0x288ce40` invalidates the location and
clears both the typed properties and the separate attribute map. The
concrete initializer at `0x2894390` writes the invalid coordinates itself
and preserves both maps. The property representation supports the local
scalar and nested-map subset. Archive dirty history is outside this model.

An existing nonempty name changing value triggers a signal. After the
signal, any valid location triggers report `0xd4820ab3`, including when the
name stayed the same. Both capital setters dispatch the same signal and
report `0x7bbbe6e0`. Only the ordinary capital setter skips unchanged writes.
The host supplies subscribers. The controller setter stores an external ID.

## Startup, callbacks and removal

The native constructor calls growth, turn and event initialization in
sequence at `0x2892e6f` through `0x2892e85`. Power initialization follows
religion and identity at `0x2892f56`. Growth and turn initialization only
bind their parent. Power also clears all four lists while preserving
the scalar balances. Bound power reads the parent's buildings and active
project each time. Supply power rules, owner level and signal handlers.
Standalone power uses the buildings and queue passed in the context.

`World::Create` binds the city's event manager to the same resource trade
signal as the player subscribers. A standalone record can receive that
signal collection as its third constructor argument. Replacing the
subscription releases the previous one. Destroying the record, including
after failed placement, releases the current one. The resource trade
listener and its target at `0x2887210` and `0x2887180` both return immediately.
Growth and turn founding hooks also return immediately. Placement calls
them first and last around culture, citizens, buildings and the queue.
The [activation roster](city_transfer.md) uses the city's own turn manager.

The assignment at `0x2a59226` sets delayed death before destruction
listeners run. The city accessor reads the flag shared with production.
The separate transfer flag records the destruction mode.
`Player::GetCityManager` returns the existing city turn listener. The
post-load registration at `0x201de05` distinguishes it from the city roster
returned by `GetCities`. The caller still supplies decisions.

## Map and player lookups

Use `map::CityManager` with a live map instance, its player mappings and
city rosters. For queries that select the cached core, supply a second
read-only map instance and keep both maps alive. The simulator returns
borrowed records and leaves cache population and export-interface lifetime
to the host. A missing cache returns null. Both containers use the low
sixteen slot bits, as seen in the live lookup at `0x2a5cc90`
and the reflected lookup at `0x27c9920`. A lookup can return a record
with a different generation. Component validity does not test the type tag.
District edits use the placement world's valid player rosters.

The founding world's attribute queries return empty attributes for a
null plot or absent slot. Coordinate overloads compute the flat index
directly. Edits require a valid plot and allocate its attributes on demand.
For the district owner adjective, bind plot rules and the initializer's
live players. The owner is read from the district plot. An unavailable owner
returns `Unknown Owner`. A mapped player's missing configuration string
returns an empty view. Player 64 uses the shared configuration fallback.

## Yields

Bind plot rules before city initialization and supply aligned building and
yield collections for [city yield calculations](city_yield.md). Completion
percentages and population changes use the production component's borrowed
spans. Refresh bindings after resizing lists. The per-population modifier
uses raw signed Q8. Production bonuses and powered row changes use whole
units. Indexed yield lists have independent fallback values. Regional
stacking rejects `-1` and indices at or above the yield count before lookup.
Unit creation requires a valid unit index.

* `GetCityYields` calculates every entry directly, retaining separate base
  and modifier values even when the game has a cached yield.
* `GetCityBuildingYields` emits owned buildings in definition order. A
  pillaged building remains in the list with zero yields.
* `GetCityBuildingPotentialYields` emits one row per definition, leaving
  missing definitions zero. It uses the requested power flag, applies
  building modifiers, then adds extra regional yield from the exact
  prerequisite district when present. Supply that district type through
  the definition's prerequisite field and regional extras by plot.

## Evidence

The pinned Linux XP2 disassembly establishes these branches and the
component return identities. The local `c6-re` Linux city wire and district
state notes distinguish the components, two property maps and district
roster. [Direct tests](../tests/city_state.cpp) use synthetic records,
definitions and map data. [Founding](../tests/found_city.cpp) checks signal
order, the two initialization paths and unchanged gameplay RNG calls.
[Transfer](../tests/city_transfer.cpp) checks the saved property and transfer
flag. [Map tests](../tests/map_instance.cpp) cover independent supplied
views, missing slots, stale generations and edits on a wrapped map.
The ownership contract comes from `c6-re/docs/linux-city-district-state.md`
and the pinned ELF. No original-engine comparison ran for these functions.
