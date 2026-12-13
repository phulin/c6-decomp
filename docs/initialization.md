# Linux XP2 new-game initialization

The [function records](functions/initialization.tsv) link the tests and
known gaps for the script-map path starting at
`Game::Initializer::InitializeNewGame` (0x29f6380). The caller supplies the
configuration and manager dependencies. [PostInitialize](autoplay.md) and subsequent updates
are separate calls.

## Running the model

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

The supported roster has 64 gameplay slots. Scratch player 64, reusing freed
allocation slots, some player instance internals and individual XP2 command
registrations are missing. Serialized World Builder maps return false.
Generator path resolution, Lua execution, non-gameplay logging, telemetry and
engine test harness work are outside this component.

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
The remaining checks use synthetic inputs and recorded callback order in
the C++ test. No live engine comparison was performed.
