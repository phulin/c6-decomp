# Linux XP2 new-game initialization

The [function records](functions/initialization.tsv) link the tests and
known gaps for the new-game path starting at
`Game::Initializer::InitializeNewGame` (0x29f6380). The caller supplies the
configuration and manager dependencies. [PostInitialize](autoplay.md) and subsequent updates
are separate calls.

## Running the model

For live game, map and rules bindings, see [component startup](game_components.md).

Bind `initialization::Initializer` to a configuration, the [turn processor](turn.md),
two distinct Random streams and an Effects implementation. Keep these objects
alive throughout setup. Use a fresh processor and initializer for a fresh game.
The setup model borrows the generated geometry through `map`. Assign it before
player start selection. The map generator can write `parameters`, install
starting plots through `SetStartPosition` and use both streams. The existing
CLI setup command and snapshots are independent.

If `Initializer::visibility` is bound, supply the map by the end of the
`initialize_map` callback. The [visibility manager](visibility.md) reads
both axes and wrapping flags from this map. It initializes existing players,
then allocates later arrivals after each roster refresh. Generation restores
the message suppression switch before running the map script.

## Configuration resolution

The exported context calls at 0x2c7d0ea and 0x2c7d13a invoke
`ResolveScriptedValues` and `ResolveRandomValues` separately. Invoke the
ones the host requests before new-game initialization. Populate the slot
array and call `Configuration::UpdatePlayerLists` after external changes.

* Scripted resolution reuses an open World Builder database or opens a
  resolved `.Civ6Map`. Missing files and unavailable databases are successful
  no-ops. Supply `MapFiles::read_players` with the deserializer, including
  the participant list, and `copy_values` with the player variant copy.
  Each minor in the file consumes one unit of `city_state_count`, even
  when all slots are occupied. Zero skips all minors. Missing counts use −1.
  Matching tests level, civilization and leader against the current values
  of the cached participants. Fallback searches all slots for statuses
  0 or 5, then a slot outside statuses 0, 1, 3, 4 and 5. Only the final
  refresh adds newly filled slots to the participant list.
* World Builder editing bypasses random resolution. Otherwise
  `RandomResolution` supplies the leader pool, per-participant resolver and
  city-state resolver. All calls run even after a failed choice. The host
  owns any random draws in those callees.

## Map generation

The [map generator records](functions/map_generation.tsv) cover the script
bindings and their callers. Bind `map_files` to provide a script path and
optionally resolve it through the engine. A failed lookup keeps the original
path. Use paths within the native buffer limit and ordinary file names.
Without this binding, `Effects::ResolveScriptPath` supplies the script kind.

Bind `map_scripts` to run the generator against a synchronous Lua host.
Otherwise the existing generator steps and Effects calls supply its work.
Provide the path through `map_files` when using the Lua host. Supply map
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

## Command and operation registration

The base component pass initializes the managers. Bind the command
registries through `city_commands` and `commands`, and the operation
registries through `city_operations` and `operations`. The
`register_xp2_commands` hook runs before the local registrations.
`InitializeComponents` installs the eight city command slots, the base
and XP2 city Build handlers, the available [unit operations](unit_operations.md)
and finally the XP2 Upgrade command. Replacement preserves the slot.
The unit command manager must already have run its own `Initialize`.

Supply `operation_worlds` for world-dependent handlers and bind actor
contexts after registration. The synthetic registration check observes
the first three registries from the last command factory. Missing operation
definitions leave empty slots. City commands without an implementation
retain their IDs and reject execution.

## Team setup

Team lookup reads the first member's current configuration, even if that
member is dead. Missing and empty teams both give −1. The minor predicate
requires the exact minor civilization level. Roster construction places
any unrecognized level in the minor list.

Configuration uses slot ID order. Supply definition hashes and collection
indices, complete lookup tables for the referenced types, and ordered era and
agenda rows. The default date conversion uses Standard speed and calendar
with an Ancient start. Supply `turn_from_date` for other rules. The initial
era needs a valid era row for agenda selection. An invalid reference there
raises an exception. Supply speed turn increments separately to calculate the
turn limit. An empty speed table falls back to 500 for speed-based limits.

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

The [player functions](functions/player.tsv) use the existing initializer
and processor. The manager looks up IDs 0 through 64 directly. For the
64 gameplay players the processor's valid bit represents an occupied
pointer slot. An eliminated player still has a slot. Its current life
flag belongs to the processor, while the initializer owns its historical
flag. Team and control queries read the current configuration. An absent
team is -1. Configuration indices of 64 and above use one fallback slot.

ID 64 has its own player and turn fields outside the scheduler. The
initialization parameters at `0x263d8b0` default the handicap to -1.
`GetScratchPlayer` selects ID 64 and sets the scratch flag. The branch
at `0x2b2f51e` bypasses both the alive write and the historical flag.
A forced refresh of an initialized scratch player still rebuilds lists,
initializes visibility and reports the player. The non-hotseat engine
selection accepts an allocated ID 64. The scratch entry has no playable
turn, unit creation path or city roster in this model.

The ID table and allocation order serve different lookups. Removal leaves
a hole marked -1. The next allocation fills the earliest hole. Native list
construction scans exactly the first 64 physical slots, including holes
in this bound. A scratch allocation can therefore put another player
outside the list scan. Removing one player calls `uninitialize_player`
while the instance is accessible, clears the slot and rebuilds lists
before `player_removed` (report `0x45cc4a59`). Whole-manager teardown
clears the guard first, visits occupied slots in order and clears all
lists once at the end. Supply external component cleanup in the teardown
hook. These steps are separate from an in-game defeat.

The player lookup, life and team addresses also appear in the local
`c6-re/tools/linux/skip_turn_handler_query_audit.py` and
`unit_placement_audit.py`. The scratch, allocation and teardown branches
come from the pinned XP2 disassembly. The new checks in
`tests/initialization.cpp` and `tests/elimination.cpp` are synthetic.

## Boundaries

Effects are mandatory synchronous calls. In particular, the host handles
unbound component bodies, AI systems and random agenda selection, map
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
individual XP2 command registrations are missing. World Builder file contents,
Lua execution, engine path lookup, non-gameplay logging, telemetry and engine
test harness work are outside this component.

## Evidence

The synthetic `test_new_game_defeat` in `tests/elimination.cpp` starts two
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
