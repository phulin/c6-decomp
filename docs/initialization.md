# Linux XP2 new-game initialization

The [function records](functions/initialization.tsv) link the tests and
known gaps for the new-game path starting at
`Game::Initializer::InitializeNewGame` (0x29f6380). The caller supplies the
configuration and manager dependencies. [PostInitialize](autoplay.md) and subsequent updates
are separate calls.

## Context catalogs

[ContextStream](../include/Serialization/GameStream.hpp) represents the
database and catalog part of XP2's context. The [records](functions/context_catalog.tsv)
distinguish the completed accessors from four partial lifecycle methods.

* Pass ownership of configuration and gameplay connection interfaces to
  `Initialize`. With `Database::SQLiteConnection`, the host keeps both SQLite
  handles alive and closes them after the wrappers are released. The configuration
  object belongs to the attached initializer. The host supplies ready connections
  in place of engine paths, database loggers and connection creation. When the
  logging service is present the context configures `GameCore.log` before
  publishing itself. The Linux host logging vtable at `0x53a5fe0` points to
  `SetLogFileName` and `GetLogFile(unsigned int)` at address-point offsets
  `0x40` and `0x48`. The simulator exposes only those two operations.
  Acquiring engine interfaces via `SetEngineUtility` remains pending.
* Call `StartupGame` with the gameplay database available, including
  `TypeProperties` for named rows. It replaces definitions, capabilities and
  tags in that order, then loads definitions and initializes yield indices.
  The capability manager is bound to the initializer and inherits the existing
  engine allowance query. The capability and tag SQL comes from XP2
  `0x29653b0` and `0x2d52630`. The catalog path ends before the native game
  factory and manager startup. The host still owns the game and its components.
* Call `ShutdownGame` to clear the game globals, release the catalogs and
  restore the previous initializer binding. The databases stay open.
  `Uninitialize` independently releases gameplay and configuration connections
  in that order. XP2 leaves the context and configuration slots set here.
  The simulator clears them on destruction of the current context to avoid
  dangling references. Use one active context at a time.

The [SQLite test](../tests/GameCore/Definition/Repository.cpp) covers startup,
replacement, release and restart on synthetic rules. The
[repository audit](../tools/definition_repository.py) checks DWARF ownership,
getter offsets and the distinct native release sequences. Full engine startup,
game teardown and native context destruction remain outstanding.

## Running the model

For live game, map and rules bindings, see [component startup](game_components.md).

Bind `Simulation::Initialization::Initializer` to a configuration, the [turn processor](turn.md),
two distinct Random streams and an Effects implementation. Keep these objects
alive throughout setup. Use a fresh processor and initializer for a fresh game.
The setup model borrows the generated geometry through `map`. Assign it before
player start selection. The map generator can write `parameters`, install
starting plots through `SetStartPosition` and use both streams. The host can
[divide starting regions and query plot fertility](start_regions.md) on
the generated terrain before choosing player starts. The existing
CLI setup command and snapshots are independent.

For [live map setup](map_instance.md), bind `Initializer::map_instance` before
initializing the game. This uses the same geometry and visibility manager for the
initial setup and the script dimensions. The map script supplies the dimensions
and edits the initialized plots.

Without that binding, if `Initializer::visibility` is bound, supply the map by the end of the
`initialize_map` callback. The [visibility manager](visibility.md) reads
both axes and wrapping flags from this map. It initializes existing players,
then allocates later arrivals after each roster refresh. Generation restores
the message suppression switch before running the map script.

## Restoring players

[Player stream interface](../include/Serialization/PlayerStream.hpp) · [Function records](functions/player_restore.tsv)

Initialize the manager before calling `ReadPlayerManager`. XP2 reads the
manager version and unsigned count, resets the live count, then reads each
signed ID and initializes that player with the serialization flag. It calls
the supplied player reader immediately for each entry. The writer uses the
ordinary player count and walks that many allocation slots from the front.
A scratch slot inside that prefix is visited. The simulator throws if a
hole occurs there. The native writer assumes a populated prefix.

Use `PlayerStream::WritePlayer` and `ReadPlayer` for version 47. Bind
`PlayerRecords` to the player's formations, `GoodyHut::player_goodies` and
government bonuses. Supply the definition hashes in collection order.
`WritePrefix` and `ReadPrefix` remain available for the initial fields alone.
The prefix occupies 98 bytes. Both readers reject a version other than 47
at the first word and require the owner ID to match the manager entry.
After checking the supplied bindings, the reader calls the influence map
hook before reading the header, matching `0x2b4f4ae`. A rejected header
can therefore leave that service initialized. A valid prefix restores
player and processor flags and rebuilds the alive, historical and team
lists at `0x2b4f9ca` before the formation reader runs.

The formation reader restores slot order, generation counter, free list,
cached path and archive identity. Bind movement services to the restored
formation's `cache`. Units are read later, so this pass does not attach them
or recalculate moves. Player loading is incremental. Failure can leave
earlier state changes in place.

### Reloading a populated roster

The pinned Linux XP2 readers for formations (`0x2b050a0`), cities
(`0x2a5baa0`), districts (`0x2ae3240`), governors (`0x2b0cf40`) and
units (`0x2ba9220`) use the same branch order. Version 65537 compares the saved capacity with
the current allocation before reading the count. A difference calls
`Destroy` then `Reserve`. This releases live objects in increasing slot
order and allocates eight-slot blocks, even when the saved count is zero.
Matching capacity skips both calls. The shared formation and unit reader
requires version 65537 and a 16-bit slot width before changing the roster.
Each explicit slot goes through `AddAt`, which reserves
through the requested low word and returns an existing object unchanged
or unlinks a free slot and constructs a new one. The child reader then
fills that object. A new generation rekeys the local map nodes in place.

The serial and free chain follow the bodies. The native free-chain loop writes
the next index into each previous entry and terminates the last entry
with the all-ones sentinel. It never removes omitted live entries.
Consequently a current-format save that marks a retained live slot free
would overwrite its live linkage. In the formation listing the link
written by `AddAt` at `0x2b056a0` occupies offset 8 of the same entry.
The five local readers reject this unsafe combination. They validate the
generation's low word, slot partition and chain endpoints before installing
links. A full block uses all-ones head and tail and carries no links.
A rejected load can already have edited objects. The checks on malformed
records are local safeguards. They do not model native memory corruption.

Formation `Reset` delegates to `Clear` at `0x2b05290`, which keeps the
blocks and rebuilds an ascending free list. `Destroy` at `0x2b059f0`
also releases the blocks. The [function records](functions/player_restore.tsv)
and synthetic tests cover this distinction, matching and changed capacity,
generation changes, rejected headers and overlap, and unchanged RNG.
This is static and synthetic evidence. The archived comparisons below
exercise ordinary reads and do not measure native reload behavior.

The player operators include village counters, version 4 bonuses and
version 2 eras. The bonus reader resets amounts in the supplied definition
order and applies hash/value pairs. The era reader resolves both player and
game era hashes. Each checks its own version before changing its fields.
Optional `PlayerRecords` bindings restore [cities](player_cities_stream.md),
[districts](district_stream.md), [citizen names](player_names.md),
[research and culture](research_stream.md), [treasury and resources](player_economy_stream.md),
[religion and Great Person points](player_faith_stream.md), [units](unit_stream.md),
[statistics](stats.md), [Congress and influence](player_council_stream.md),
[governors and loyalty](player_governor_stream.md), [espionage](player_spy_stream.md),
[quests and improvements](player_quests_stream.md), Heroes, diplomacy, trade and [properties](player_property_stream.md) in native order.
For each remaining `PlayerPart`, supply a callback that handles exactly that
substream and returns true. Missing handlers and false returns throw. The
caller owns the unbound component codecs and external AI data. Influence-map
initialization and agenda setup have separate hooks. Without a stream override,
the reader calls `InitializeAgenda` on each nonempty entry before reading its
visibility. A sentinel leaves the corresponding entry of the resized list
intact. Loading an agenda skips the insertion report and signal. The local
reader bounds the eager agenda allocation to 16 MiB and expects the four
XP2 resource usage entries in the emissions vector.
The participant section runs for every player who was ever alive, including
defeated players. It contains discovery arrays, external AI records, agendas,
permissions and modifiers. The property map, hut replacements, avoided events
and three terrain or damage vectors follow for all players. The reader then
initializes listeners. The tests use synthetic callbacks for these boundaries.

### Recorded player sections

A local comparison used 2,832 version 47 `*-player-*-0.bin` files under
`c6-re/artifacts`. Reading and rewriting the formations, village and bonus
sections beginning at byte 98 matched 978,888 bytes. All 6,423 embedded
formations also matched the corresponding separate formation files. In
`linux-international-trade-completion/native-1/action/after-player-0-0.bin`,
slot zero holds generation five. The restored free list and serial predict
ID 524294 on the next allocation.

The 98-byte prefixes and final 656 bytes also round-tripped for all 2,832
records. For the latter check a local harness supplied a synthetic middle,
then read the 42 improvement pairs, empty avoided event list and vectors of
17, 29 and 29 integers. The harness obtained definition keys from each
record. This checks wire preservation with those keys. The comparisons
exclude the intervening substreams and do not exercise a live game load.

A separate offline check used the 48 player records from the six action
directories in [the unit stream comparison](../tests/unit_stream.py). The
harness located eras at the end of each unit manager and took definition
keys from the records. Reading and rewriting matched 4,704 prefix bytes,
6,232 formation bytes, 4,608 bonus bytes and 576 era bytes. Gameplay and
map seeds and call counts stayed unchanged in the simulator. This checks
the selected fields with those keys, without validating registry order or
loading intervening components.

The XP2 game reader calls `Player::InitializePostLoad` on each historical
player at `0x2d7b2d3`. Bind a `Simulation::CityTransfer::Roster` for each such player.
After nine external AI lifecycle calls, the player fills missing sight
caches on living, placed units. Delayed death alone does not disqualify a
unit. This pass leaves visibility counts unchanged. For each city, it
clears slot references to Great Works with a missing type, then consumes
the pending citizen flag and refreshes appeal in city index order.

The local Linux archive postlude audit identifies the sight call at
`0x2b32d1d`. The pinned XP2 disassembly and debug types supply the call
order, field names, version checks and widths. Local research includes
`c6-re/docs/linux-player-header-versions.md`, `linux-player-components.md`
and `linux-player-eras.md`. Tests use synthetic version 47 player streams,
unsupported headers and synthetic live city and unit state.
No engine comparison or complete save round trip was performed.

## Configuration input

[Configuration](functions/configuration.tsv) accepts a typed property map by assignment.
The game and player fields are decoded into the live configuration. The map
binds directly to the owned `MAP_ROOT` child. The separate fallback slot
and supplied definition tables survive assignment. Use `EditGameValues`
and `EditPlayers` to change the decoded fields. Other properties are retained
as input data in the root and in each slot’s `variants`. They do not track
subsequent edits to decoded fields. Call `UpdatePlayerLists` after direct slot
changes to refresh both the IDs and the pointers returned by `GetParticipants`.

The XP2 game configuration reader at `0x28e5a10` consumes the version word,
root map and unsigned player count. It reads at most 64 player maps in slot
order, replacing each corresponding root player, then refreshes participants
and assigns missing teams. Root assignment alone leaves missing teams alone.
Synthetic tests check zero, short and oversized counts, the next unread byte,
and the absence of random draws. The property adapter handles the observed
typed lists, maps, narrow strings, numeric scalars and selected arrays.
The host key registry and malformed input behavior remain outside this check.

The optional `check_initialization <xp2benchmark.civ6save>` comparison reads
the host’s versioned root at offsets 8,914 through 65,936. The supplied save
has SHA-256 `a328d643201cb11ba226eee46c782f85b0df36b2a7a4e1a32372da8abe9cddb8`.
The test checks the stream extent, game and map settings, enabled and required
mod IDs, player zero’s civilization and leader, and all 64 slot statuses,
levels and teams. The original host observations in
`c6-re/docs/linux-saved-configuration.md` cover the mod IDs and player zero.
This file continues with User settings, so the comparison covers only the
shared root and assignment. It does not exercise the module’s trailing player
records or load the compressed game.

## Configuration resolution

The exported context calls at 0x2c7d0ea and 0x2c7d13a invoke
`ResolveScriptedValues` and `ResolveRandomValues` separately. Invoke the
ones the host requests before new-game initialization. Populate the slot
array and call `Configuration::UpdatePlayerLists` after external changes.

* Scripted resolution reuses an open World Builder database or opens a
  resolved `.Civ6Map`. Missing files and unavailable databases are successful
  no-ops. Bind `MapFiles::database` to the host's borrowed serialization
  connection. The player reader uses the active context for the player manager,
  definitions and gameplay queries. It builds a temporary configuration from
  the map. Each selected slot receives a replacement copy of the source values,
  retaining its destination ID and parent configuration.
  Each minor in the file consumes one unit of `city_state_count`, even
  when all slots are occupied. Zero skips all minors. Missing counts use −1.
  Matching tests level, civilization and leader against the current values
  of the cached participants. Fallback searches all slots for statuses
  0 or 5, then a slot outside statuses 0, 1, 3, 4 and 5. Only the final
  refresh adds newly filled slots to the participant list.
* World Builder editing bypasses random resolution. Otherwise pass
  `LeaderSetup::Resolution()` for [leader and city-state selection](leader_setup.md)
  on the gameplay stream. A caller can also provide its own `RandomResolution`
  callbacks. All calls run even after a failed choice.
* Run `LeaderSetup::ResolveDependentValues` when requested by the host.
  It sets the starting year and turn, applies participant defaults, resolves
  hidden players and fills missing teams. Each resolution call precedes
  new-game initialization and is independent of the others.

## Map generation

The [map generator records](functions/map_generation.tsv) cover the script
bindings and their callers. Set the path with `config.EditMapConfiguration().SetScript(path)`
and bind `map_files` to optionally resolve it through the engine. A failed lookup keeps the original
path. Use paths within the native buffer limit and ordinary file names.
Without this binding, `Effects::ResolveScriptPath` supplies the script kind.

Bind `map_scripts` to run the generator against a synchronous Lua host.
Otherwise the existing generator steps and Effects calls supply its work.
Use the [map configuration](functions/configuration_map.tsv) for the size, wrap flag and seed. Supply map
definitions in dense collection order with unique hashes.

1. Create one Lua thread and load the script. A failed load frees the
   thread immediately. A valid thread sets dimensions and the size index
   from the map definition. An unknown size defaults to 64×32 and index −1.
2. The optional `GetMapInitData` receives a signed 32-bit map type hash.
   A callable global with an unresolved map row raises a logic error here.
   XP2 dereferences the row without a null check. A table result overrides
   non-nil fields in width, height, horizontal wrap, vertical wrap, top
   latitude and bottom latitude order. Lua supplies the conversions.
3. The caller ignores that query's return flag. It resets the map seed,
   initializes the map and attempts `GenerateMap`. Failed loads still reach
   the reset and initialization. Supply host map storage at `initialize_map`.
   Use `Generator::GetRandomNumber` for the terrain builder's Lua RNG call.
   The host checks both arguments and represents a failed check with
   `nullopt`. A valid bound narrows to 16 bits before drawing.
4. Generation and default start assignment observe the map seed without
   drawing. Both require a non-nil global and a successful call. The host
   reports missing and failed entry points separately. The generator requests
   a full collection under the script lock after the protected call, including
   failed calls. The generator releases the thread before gameplay scripts load.

`GetGameInitialItemsOverrides` is a separate optional query. Start with the
caller's five arrays of flags. Read each subtable in Lua traversal order,
applying only numeric keys converted to IDs 0–63 with boolean values. The
query succeeds for an empty result table. There is no call to this query
from `InitializeNewGame`.

For serialized maps, bind `MapFiles` with database access. The host performs
player remapping, required configuration and game state reads at the
corresponding steps. Supply the restored map and managers by the end of the
state read. The map signal precedes suppression of visibility messages and
placement. Only this branch enables the fallback script for missing starts.
Successful placement loads a sibling `.lua` file before gameplay scripts.
The serialized path skips the generator seed reset. Both paths close the
database through `close_world_builder_map` on normal return.

### Applying script choices to the live map

Use [ScriptMap](../include/GameCore/Map/Script.hpp) inside the host's `GenerateMap`
call or `Effects::GenerateRandomMap`. Bind the initializer's
[map instance](map_instance.md), its visibility manager and the same
[starting grants](starting_grants.md) used by the founding world. Supply
the [terrain and feature rules](terrain.md), impassable sets and
[plot yield definitions](plot_yield.md) before generation. The roster
exists when generation begins. Obtain plot references after the script
dimensions have taken effect.

```cpp
Simulation::Initialization::ScriptMap script{*game.EditMap()};
script.SetTerrainType({index, terrain});
const auto* plot = script.GetPlotByIndex(index);
if (plot && script.CanHaveFeature(*plot, feature))
    script.SetFeatureType(*plot, feature);
if (plot && script.CanHaveResource(*plot, resource).value_or(false))
    script.SetResourceType(*plot, resource, quantity);
```

The host chooses the order of edits, geography passes, checks and starts.
An explicit setter can bypass eligibility. Each call uses the live rules,
so later queries see earlier writes. These calls make no direct draws.
Use `Generator::GetRandomNumber` for explicit map draws. Subscribers
can have their own RNG effects.

* `SetTerrainType` accepts a plot, dense index or X and Y followed by the
  terrain. A bad argument count or missing plot causes no edit.
  `GetPlotXY` uses axial deltas from zero for two arguments and from
  the first two coordinates for four. `CalculateAreas` fills missing
  areas. `RecalculateAreas` rebuilds both areas and landmasses.
* `CanHaveFeature` skips the shape check by default. Passing false or
  an empty table enables it. The table applies `IgnoreExisting`,
  `CheckMultiTiled`, `DontCheckMultiTiled`, `Direction` and `Feature`
  in order. Supply indices for shape checks. A failed placement search
  can still return a one-element list containing the origin. Supply
  valid plot indices in Lua traversal order for explicit layouts.
* The resource query uses definition lookup. For an unknown row XP2
  returns one result without pushing a boolean. The C++ view returns
  `nullopt` and leaves Lua stack handling to the host. The setter uses
  the type index resolver and clears an unresolved resource. A resolved
  resource requires a quantity. A direct count edit clamps negative inputs
  to zero. A delta wraps through 32-bit addition and 16-bit storage.
  Adjacent resource counts sum quantities. Map totals count deposits.
* `SetStartingPlot` takes a player reference converted to an ID and a
  current plot. It updates the configuration, plot flags and player location.
  A missing player is ignored. On the script path an unplaced required
  player prevents all starting grants. Earlier edits remain visible.

The [function records](functions/map_generation.tsv) and
[direct tests](../tests/GameCore/Map/Instance.cpp) cover converted script arguments,
rejected edits and a two-player setup through Settler placement.
The tests supply synthetic rules and placement queries. The host handles
Lua conversions, scoped references, script execution and map choices.
The binding uses the XP2 library identified in [the handoff](../HANDOFF.md)
and the map vtable recorded in
`c6-re/artifacts/linux-unit-event-effects/combat-queries/defender-vtables.txt`.

## Command and operation registration

The base component pass initializes the managers. Bind the command
registries through `city_commands` and `commands`, and the operation
registries through `city_operations` and `operations`. The
`register_xp2_commands` hook runs before the local registrations.
`InitializeComponents` installs the eight city command slots, the base
and XP2 city Build handlers, all 70 [unit operation](unit_operations.md)
registrations and finally the XP2 Upgrade command. Replacement preserves the slot.
The unit command manager must already have run its own `Initialize`.

Supply `operation_worlds` for world-dependent handlers and bind actor
contexts after registration. The synthetic registration check observes
the first three registries from the last command factory. Missing operation
definitions reject registration. Missing gameplay handlers can come from
`operation_worlds->factory`. Remaining unbound operations and city commands
retain their IDs and reject requests.

## Calendar and turn limits

`Configuration` defaults to the Standard calendar and speed. Supply
`month_count`, `season_count`, `game_speeds`, `eras` and `start_eras` from
the loaded definitions in collection order. Each speed has a type hash and
ordered increments containing turns and months per turn. Keep the rows
dense. The live queries in `GameCore/Game/Calendar/TurnDates.hpp` take the configuration by
reference. The command line keeps the checked Standard conversions.

`GetStartTurn` converts the configured starting year at month zero. An
explicit year takes priority over the year of the matching start-era hash.
The calendar origin is separate. Standard and calendar zero always start at
−4000. The other calendars resolve an era index to a hash and use the first
matching start-era row, defaulting to −4000. The optional `turn_from_date`
hook replaces the conversion. A nonempty `speed_turns` list overrides
the turn-limit increments for callers that supply those counts separately.

The conversion functions use signed 32-bit wrapping arithmetic. Positive
turns count from 1. Zero and negative turns pass through without subtraction.
The month and season definition counts each have a lower bound of one.
Division truncates toward zero, including when converting a negative month
to a year. In the table, `t` is elapsed turns, `y` is years since the
origin after clamping the input year to the origin, `m` and `s` are the
two counts and `r` is the signed remainder of the input month divided by
`m`. Add the origin in months to the forward result and one to the inverse.

| Calendar | Elapsed months | Elapsed turns from a date |
|---|---|---|
| Zero, Standard or Standard From Start Era | Accumulate the speed increments through `t` | Locate `y * m` in those increments |
| Years | `t * m` | `y` |
| Bi-Yearly | `2 * t * m` | `y + r / (m / 2)` for `m >= 2`, otherwise `y` |
| Months | `t` | `y * m` |
| Seasons | `(t * m) / s` | `(r / s) * y` |
| Other | 0 | 0 |

The speed index accepts in-range indices and resolves hashes above 2047.
A failed conversion selects index zero for dates. Both directions extend
the last increment beyond its end. For the inverse, a divisor below one
becomes one after computing the unadjusted segment length. A missing speed
definition yields turn 1. A speed with no increments uses elapsed years.
The forward query throws if XP2 would dereference a missing speed or a
missing final increment. The turn limit looks up the configured speed
directly and falls back to 500 when the row is missing or the sum of
turn counts is nonpositive.

The pinned XP2 queries at `0x2964bf0`, `0x2964670` and `0x2964df0`
supply the arithmetic. In particular, the bi-yearly and season formulas
are asymmetric. The Linux culture notification research in
`c6-re/docs/linux-culture-auto-notifications.md` identifies the month-zero
initializer path. Replaying the archived `b5302ef` Standard fixture through
`check_rules` matched 1,006 month/year pairs and 25,044 dates. The other
branches use synthetic tests. No engine ran for this comparison.

## Team setup

Team lookup reads the first member's current configuration, even if that
member is dead. Missing and empty teams both give −1. The minor predicate
requires the exact minor civilization level. Roster construction places
any unrecognized level in the minor list.

Configuration uses slot ID order. Supply definition hashes and collection
indices, complete lookup tables for the referenced types, and ordered era and
agenda rows. The initial era needs a valid era row for agenda selection.
An invalid reference there raises an exception.

* A context seed uses Random initialization, clearing calls, resets and locks.
  Game initialization locks gameplay RNG while creating managers, setting
  initial turn 1 and building the identity order. It unlocks before validating
  the start era, applying the calculated turn and resetting boosts. Only a
  zero gameplay seed then triggers a reset. Map RNG always resets after the
  generator obtains map data. A reset preserves the call count.
* Bind [capabilities](capabilities.md) to evaluate participant allowances
  during locked setup. The boost manager resets before the optional seed
  reset. It can come from starting grants or an explicit binding, which
  also sets the manager for those grants. Supply the culture and technology
  component indices in `ResearchComponents` to run [research initialization](research_init.md)
  within the host's component loop. The order matters for random costs.
* The roster accepts statuses 1 and 3. A major needs both civilization and
  leader. Other levels can lack a leader. The player manager rebuilds living
  and historical lists in allocation order, including teams for ever-living
  majors. Signals use a second configuration pass after waiting for AI jobs.
  Hotseat chooses an active living human first, then any living human,
  otherwise 1000. The processor owns the turn fields and initial player flags.
* Start selection can reuse a location, capital, unit or configured position.
  With [starting grants](starting_grants.md) bound, the live roster checks
  the raw settler hash against numeric unit types and falls back to its
  first entry. Otherwise the host supplies the lookup results. Without a
  position it tries leader, civilization and then random starts of the
  correct level. Matches use ascending plot index and a
  gameplay RNG draw only for multiple candidates. Assigning a player replaces
  that plot's marker, updating both the configuration and the starting values.
  Validation checks all ordinary living players before initial grants. Team
  pairs are collected before any permanent alliance or visibility callback.
  The [contact manager](contact.md) on discovery handles both alliance
  changes and diplomatic visibility rechecks. Bind `RelationEffects::sight`
  for [shared map sight](sight_sharing.md).
* The script path returns false on path, generation or placement failure.
  It restores the previous visibility setting and clears the generation flag
  on normal returns. Already-applied setup changes and draws persist.
  Exceptions from supplied dependencies have no rollback guarantee.

## Player lookup and lifetime

The [gameplay views](player_views.md) describe access to a player's live
managers and the lifetime of its owned state.

The [player functions](functions/player.tsv) use the existing initializer
and processor. The manager looks up IDs 0 through 64 directly. For the
64 gameplay players the processor's valid bit represents an occupied
pointer slot. An eliminated player still has a slot. Its current life
flag belongs to the processor, while the initializer owns its historical
flag. Team and control queries read the current configuration. An absent
team is -1. Configuration reads at indices of 64 and above use one fallback slot.

`SetPlayerStartPositionConfig` accepts IDs 0 through 64. It writes the
configuration, updates starting values for an allocated player and then
reports the change even when the player was absent. The scratch write
reaches the fallback through the inline vector on the new-game path.
`EditPlayerConfiguration` at `0x29fbd20` indexes directly. The vector
starts at configuration offset `0x90`, with inline data at another `0x28`
and a stride of `0x20`. Initialization resizes to 64 at `0x28e455e`.
The capacity comparison at `0x28e62ce` keeps the data inline on equality.
Index 64 therefore addresses `0x8b8`, where `0x28e45a0` initializes the
fallback. The model uses an explicit alias here. It throws for direct edits
above 64, where native indexing is unchecked. The position setter filters
such IDs before any edit.

ID 64 has its own player and turn fields outside the scheduler. The
initialization parameters at `0x263d8b0` default the handicap to -1.
`GetScratchPlayer` selects ID 64 and sets the scratch flag. The branch
at `0x2b2f51e` bypasses both the alive write and the historical flag.
A forced refresh of an initialized scratch player still rebuilds lists,
initializes visibility and reports the player. The non-hotseat engine
selection accepts an allocated ID 64. The scratch entry has no playable
turn, unit creation path or city roster in this model.

The manager exposes two 65-entry tables keyed by player ID. A free entry
is -1 in both. For an allocated player, `GetPlayerToID` holds that player's
ID and `GetPlayerToIndex` holds its physical slot. Allocation updates both
before creating components. Visibility uses the index table when the player
manager is initialized. Standalone visibility setups may provide allocation
order directly.

The list getters borrow cached vectors. Each category uses one ordered ID
vector for the native ID and instance views. Resolve IDs with `GetPlayer`
when instance state is needed. Defeat changes the live flag immediately.
List changes become visible on `InitializeLists`. Historical lists retain
defeated players, and the team map includes only historical majors with
a team. Clearing lists leaves both allocation tables intact.

Removal leaves a hole marked -1. The next allocation fills the earliest
hole. Native list construction scans exactly the first 64 physical slots,
including holes. A scratch allocation can therefore put another player
outside the list scan. Removing one player calls `uninitialize_player`
while the instance is accessible, clears the slot and rebuilds lists
before `player_removed` (report `0x45cc4a59`). Whole-manager teardown
clears the guard first, visits occupied slots in order and clears all
lists once at the end. Supply external component cleanup in the teardown
hook. These steps are separate from an in-game defeat.

After assigning a new player, `InitializeListeners` registers the
[player event manager](player_events.md) and then calls the host
`listeners` step. `InitializeCivilization`
returns immediately at `0x2b30eb0`. Both new-game setup and tribe
conversion follow that sequence around their existing era and control work.

The player lookup, life and team addresses also appear in the local
`c6-re/tools/linux/skip_turn_handler_query_audit.py` and
`unit_placement_audit.py`. The scratch, allocation and teardown branches
come from the pinned XP2 disassembly. The cached vectors and index table
also appear in `c6-re/tools/linux/combat_player_snapshot.py` and
`movement_alliance_layout_audit.py`. The archived roster test supplies
the four occupied slots from `artifacts/camp-clear-inputs-1/before-runtime.json`.
It checks two cached sequences from `before-combat-players.json` and
four allocation indices from `before-metadata.json`. These snapshots
cover one initial roster. Defeat, hole reuse, scratch and teardown checks
use synthetic inputs.

## Agenda selection

Bind `Initializer::agenda_rules` before setup to install historical agendas
and draw for matching eras and civic completions. The host resolves historical
agendas, supplies the global AI state and handles manager notifications.
An optional `preference` callback supplies a signed value per player and agenda.
Missing values default to zero. No strategy or behavior tree runs here.
Without rules the host handles historical installation and random selection.

Load `AgendaRules::agendas` and `random_rows` in their respective collection
orders. Each agenda lists both exclusion directions and the indices of its
random rows. Each random row points back to an agenda and carries the game
limit and resolved XP2 religion requirement. Tags list agenda indices, including
repetitions. Leader preferences pair a random row index with a percentage.
The starting era index addresses `start_eras` directly for obsolete religion.

The XP2 selector at `0x29f7180` counts agendas held by all ever-alive majors
before constructing a shared pool. A negative limit rejects two or more prior
uses only at pool construction. Ordinary selection visits living majors in
order, temporarily adjusts weights and restores positive weights after each
player. A combined preference of at least 100 builds a separate pool of random
rows and ends selection after this player. Each attempt can consume up to
five gameplay draws for exclusions. A duplicate can reach fallback immediately.
XP2 scans positive weights in the ordinary pool as random row indices on
fallback. When a fallback reaches its limit, XP2 masks the original draw.
Supply valid indices for these cross-collection lookups. Invalid references
can raise an exception in this implementation.

`Player::AddAgenda` checks exclusions before filling the first empty slot
or appending a pair. A duplicate before that slot rejects the insertion.
Success initializes the agenda, reports `0x7124e66b` and emits
`player_agenda_added` on the game. Tests check synthetic rosters, weights,
draw counts, final seeds, exclusions, callback order and stream restoration.
These checks use the pinned XP2 disassembly and synthetic inputs. They do
not establish a match against a native game trace.

## Boundaries

Effects are mandatory synchronous calls. In particular, the host handles
unbound component bodies, AI systems, unbound random agenda selection, map
generation, gameplay scripts and diplomatic changes. Bind
`Initializer::grants` to run [starting grants](starting_grants.md) or supply
the starting-state and previous-era callbacks. The
`war` step represents reason 0x4396d725, historical agenda insertion uses
argument zero, and the player allocation report is 0x237ddda8. Bind
`Initializer::victory` to a [victory manager](victory.md) backed by the
[elimination host](elimination.md). Initialization subscribes to revivals
before player creation. After map setup and script loading it installs
global defeats and checks each living player in allocation order. Without a
manager the host receives `victory_manager`, `global_defeats` and
`player_victory`. Reports and signals
can read the state at their call site. Preserve active container traversals
during callbacks.

The host supplies the ordinary and AI component factory passes together.
Some player instance internals, non-default initialization parameters and
individual command and operation bodies are missing. World Builder file contents,
Lua execution, engine path lookup, non-gameplay logging, telemetry and engine
test harness work are outside this component.

## Evidence

The synthetic `test_new_game_defeat` in `tests/GameCore/Player/Elimination.cpp` starts two
human players on a supplied map. Each receives a Settler. Destroying the
first player's unit during its first activation triggers the stock defeat
condition, unregisters it and hands control to the second player. Neither
stream consumes a draw. Map generation and destruction signals are supplied.

The setup inputs and expected pre-update state come from the supplied
`c6-re/native/linux/new_game_fixture.c`, `new_game_startup.c` and
`c6-re/artifacts/linux-plantation-luxury/native-1/initial-summary.json` pass 0.
The script test checks turn 1, phase -1, local human 0, a new turn without
active processing, advance or update, and incomplete activation. Pending
messages and AI processing are supplied as false. This comparison covers
selected scheduler fields only. This test uses a synthetic map. A
[separate check](starting_grants.md) covers four archived starting unit records.

Control flow comes from static inspection of the pinned Linux XP2
`libGameCore_XP2.so` and local inventory. The XP2 virtual call at 0x2661396
resolves through relocation 0x3af9628 to 0x2d77d80. The boost call at
0x29f5787 resolves through 0x3abba80 to Reset at 0x2842200.
The supplied `c6-re/evidence/linux/lua-callback-inventory/gamecore.json`
identifies the Lua host methods. In `lua-runtime-trace/base30-v6/trace.jsonl`,
events 990–994 show the two protected callbacks on the same thread, followed
by a zero-argument `GenerateMap` call. The second case in `test_script_order`
checks that order with a synthetic missing optional global. The trace does
not identify the reason the optional Lua function was skipped.
`native-arena-resident-start-positions/result.json` identifies two independent
placement failure checks. The C++ tests use synthetic scripts, maps and
configuration inputs. No live engine comparison was performed.
