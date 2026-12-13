# City instance state on Linux XP2

The [function records](functions/city_state.tsv) cover the component getters,
identity, modifiers and yield lists on the [founding record](found_city.md).
[Transfer](city_transfer.md) holds the separate destruction and transfer flags.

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
flag. No original-engine comparison was run for these functions.
