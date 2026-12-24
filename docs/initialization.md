# Linux XP2 new-game initialization

The [new-game path](functions/initialization.tsv) starts at `Game::Initializer::InitializeNewGame` (`0x29f6380`).

## Context catalogs

The [records](functions/context_catalog.tsv)
distinguish the completed accessors from four partial lifecycle methods.

* The configuration
  object belongs to the attached initializer. The Linux host logging vtable at `0x53a5fe0` points to
  `SetLogFileName` and `GetLogFile(unsigned int)` at address-point offsets
  `0x40` and `0x48`.
* The capability and tag SQL comes from XP2
  `0x29653b0` and `0x2d52630`. The catalog path ends before the native game
  factory and manager startup.
* The databases stay open.
  `Uninitialize` independently releases gameplay and configuration connections
  in that order. XP2 leaves the context and configuration slots set here.

The
[repository audit](../tools/definition_repository.py) checks DWARF ownership,
getter offsets and the distinct native release sequences. Full engine startup,
game teardown and native context destruction remain outstanding.

## Execution

The [visibility manager](visibility.md) reads
both axes and wrapping flags from this map. It initializes existing players,
then allocates later arrivals after each roster refresh. Generation restores
the message suppression switch before running the map script.

## Restoring players

XP2 reads the
manager version and unsigned count, resets the live count, then reads each
signed ID and initializes that player with the serialization flag. The writer uses the
ordinary player count and walks that many allocation slots from the front.
A scratch slot inside that prefix is visited. The native writer assumes a populated prefix.

The prefix occupies 98 bytes. Both readers reject a version other than 47
at the first word and require the owner ID to match the manager entry.
The reader calls the influence map hook before reading the header at `0x2b4f4ae`. A rejected header
can therefore leave that service initialized. A valid prefix restores
player and processor flags and rebuilds the alive, historical and team
lists at `0x2b4f9ca` before the formation reader runs.

The formation reader restores slot order, generation counter, free list,
cached path and archive identity. Player loading is incremental. Failure can leave
earlier state changes in place.

### Reloading a populated roster

The pinned Linux XP2 readers for formations (`0x2b050a0`), cities
(`0x2a5baa0`), districts (`0x2ae3240`), governors (`0x2b0cf40`) and
units (`0x2ba9220`) use the same branch order. Version 65537 compares the saved capacity with
the current allocation before reading the count. A difference calls
`Destroy` then `Reserve`.
Matching capacity skips both calls. The shared formation and unit reader
requires version 65537 and a 16-bit slot width before changing the roster. The child reader then
fills that object.

The serial and free chain follow the bodies. The native free-chain loop writes
the next index into each previous entry and terminates the last entry
with the all-ones sentinel.
Consequently a current-format save that marks a retained live slot free
would overwrite its live linkage. In the formation listing the link
written by `AddAt` at `0x2b056a0` occupies offset 8 of the same entry.
The five local readers reject this unsafe combination. They validate the
generation's low word, slot partition and chain endpoints before installing
links. A full block uses all-ones head and tail and carries no links.
A rejected load can already have edited objects.

Formation `Reset` delegates to `Clear` at `0x2b05290`, which keeps the
blocks and rebuilds an ascending free list. `Destroy` at `0x2b059f0`
also releases the blocks. The archived comparisons below
exercise ordinary reads and do not measure native reload behavior.

The player operators include village counters, version 4 bonuses and
version 2 eras. The era reader resolves both player and
game era hashes. Each checks its own version before changing its fields. Missing handlers and false returns throw. Without a stream override,
the reader calls `InitializeAgenda` on each nonempty entry before reading its
visibility. A sentinel leaves the corresponding entry of the resized list
intact. Loading an agenda skips the insertion report and signal. The local
reader bounds the eager agenda allocation to 16 MiB and expects the four
XP2 resource usage entries in the emissions vector.
The participant section runs for every player who was ever alive, including
defeated players. It contains discovery arrays, external AI records, agendas,
permissions and modifiers. The property map, hut replacements, avoided events
and three terrain or damage vectors follow for all players. The reader then
initializes listeners.

### Recorded player sections

A local comparison used 2,832 version 47 `*-player-*-0.bin` files under
`c6-re/artifacts`. Reading and rewriting the formations, village and bonus
sections beginning at byte 98 matched 978,888 bytes. All 6,423 embedded
formations also matched the corresponding separate formation files. In
`linux-international-trade-completion/native-1/action/after-player-0-0.bin`,
slot zero holds generation five. The restored free list and serial predict
ID 524294 on the next allocation.

The 98-byte prefixes and final 656 bytes also round-tripped for all 2,832
records.

The XP2 game reader calls `Player::InitializePostLoad` on each historical
player at `0x2d7b2d3`.
After nine external AI lifecycle calls, the player fills missing sight
caches on living, placed units. Delayed death alone does not disqualify a
unit. For each city, it
clears slot references to Great Works with a missing type, then consumes
the pending citizen flag and refreshes appeal in city index order.

The local Linux archive postlude audit identifies the sight call at
`0x2b32d1d`. The pinned XP2 disassembly and debug types supply the call
order, field names, version checks and widths. Local research includes
`c6-re/docs/linux-player-header-versions.md`, `linux-player-components.md`
and `linux-player-eras.md`.

## Configuration input

[Configuration](functions/configuration.tsv) accepts a typed property map by assignment.
The game and player fields are decoded into the live configuration.

The XP2 game configuration reader at `0x28e5a10` consumes the version word,
root map and unsigned player count. It reads at most 64 player maps in slot
order, replacing each corresponding root player, then refreshes participants
and assigns missing teams. Root assignment alone leaves missing teams alone.

The original host observations in
`c6-re/docs/linux-saved-configuration.md` cover the mod IDs and player zero.
This file continues with User settings, so the comparison covers only the
shared root and assignment.

## Configuration resolution

The exported context calls at 0x2c7d0ea and 0x2c7d13a invoke
`ResolveScriptedValues` and `ResolveRandomValues` separately.

* Scripted resolution reuses an open World Builder database or opens a
  resolved `.Civ6Map`. Missing files and unavailable databases are successful
  no-ops. The player reader uses the active context for the player manager,
  definitions and gameplay queries. It builds a temporary configuration from
  the map. Each selected slot receives a replacement copy of the source values,
  retaining its destination ID and parent configuration.
  Each minor in the file consumes one unit of `city_state_count`, even
  when all slots are occupied. Zero skips all minors. Missing counts use −1.
  Matching tests level, civilization and leader against the current values
  of the cached participants. Fallback searches all slots for statuses
  0 or 5, then a slot outside statuses 0, 1, 3, 4 and 5. Only the final
  refresh adds newly filled slots to the participant list.
* World Builder editing bypasses random resolution. All calls run even after a failed choice.
* Each resolution call precedes
  new-game initialization and is independent of the others.

## Map generation

A failed lookup keeps the original
path.

1. A failed load frees the
   thread immediately. A valid thread sets dimensions and the size index
   from the map definition. An unknown size defaults to 64×32 and index −1.
2. The optional `GetMapInitData` receives a signed 32-bit map type hash.
   A callable global with an unresolved map row raises a logic error here.
   XP2 dereferences the row without a null check. A table result overrides
   non-nil fields in width, height, horizontal wrap, vertical wrap, top
   latitude and bottom latitude order.
3. Failed loads still reach
   the reset and initialization. A valid bound narrows to 16 bits before drawing.
4. Generation and default start assignment observe the map seed without
   drawing. Both require a non-nil global and a successful call. The generator requests
   a full collection under the script lock after the protected call, including
   failed calls. The generator releases the thread before gameplay scripts load.

Read each subtable in Lua traversal order,
applying only numeric keys converted to IDs 0–63 with boolean values. The
query succeeds for an empty result table. There is no call to this query
from `InitializeNewGame`.

The map signal precedes suppression of visibility messages and
placement. Only this branch enables the fallback script for missing starts.
Successful placement loads a sibling `.lua` file before gameplay scripts.
The serialized path skips the generator seed reset. Both paths close the
database through `close_world_builder_map` on normal return.

### Applying script choices to the live map

The roster
exists when generation begins. Obtain plot references after the script
dimensions have taken effect.

An explicit setter can bypass eligibility. Each call uses the live rules,
so later queries see earlier writes. These calls make no direct draws. Subscribers
can have their own RNG effects.

* `SetTerrainType` accepts a plot, dense index or X and Y followed by the
  terrain. A bad argument count or missing plot causes no edit.
  `GetPlotXY` uses axial deltas from zero for two arguments and from
  the first two coordinates for four.
* `CanHaveFeature` skips the shape check by default. Passing false or
  an empty table enables it. The table applies `IgnoreExisting`,
  `CheckMultiTiled`, `DontCheckMultiTiled`, `Direction` and `Feature`
  in order. A failed placement search
  can still return a one-element list containing the origin.
* The resource query uses definition lookup. For an unknown row XP2
  returns one result without pushing a boolean. The setter uses
  the type index resolver and clears an unresolved resource. A resolved
  resource requires a quantity. A direct count edit clamps negative inputs
  to zero. A delta wraps through 32-bit addition and 16-bit storage.
  Adjacent resource counts sum quantities. Map totals count deposits.
* `SetStartingPlot` takes a player reference converted to an ID and a
  current plot. It updates the configuration, plot flags and player location.
  A missing player is ignored. On the script path an unplaced required
  player prevents all starting grants. Earlier edits remain visible.

## Command and operation registration

The base component pass initializes the managers.
`InitializeComponents` installs the eight city command slots, the base
and XP2 city Build handlers, all 70 [unit operation](unit_operations.md)
registrations and finally the XP2 Upgrade command. Replacement preserves the slot.
The unit command manager must already have run its own `Initialize`.

## Calendar and turn limits

`Configuration` defaults to the Standard calendar and speed. Each speed has a type hash and
ordered increments containing turns and months per turn. The live queries in `GameCore/Game/Calendar/TurnDates.hpp` take the configuration by
reference.

`GetStartTurn` converts the configured starting year at month zero. An
explicit year takes priority over the year of the matching start-era hash.
The calendar origin is separate. Standard and calendar zero always start at
−4000. The other calendars resolve an era index to a hash and use the first
matching start-era row, defaulting to −4000.

The conversion functions use signed 32-bit wrapping arithmetic. Positive
turns count from 1. Zero and negative turns pass through without subtraction.
The month and season definition counts each have a lower bound of one.
Division truncates toward zero, including when converting a negative month
to a year. In the table, `t` is elapsed turns, `y` is years since the
origin after clamping the input year to the origin, `m` and `s` are the
two counts and `r` is the signed remainder of the input month divided by
`m`.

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
initializer path.

## Team setup

Team lookup reads the first member's current configuration, even if that
member is dead. Missing and empty teams both give −1. The minor predicate
requires the exact minor civilization level. Roster construction places
any unrecognized level in the minor list.

Configuration uses slot ID order.
An invalid reference there raises an exception.

* A context seed uses Random initialization, clearing calls, resets and locks.
  Game initialization locks gameplay RNG while creating managers, setting
  initial turn 1 and building the identity order. It unlocks before validating
  the start era, applying the calculated turn and resetting boosts. Only a
  zero gameplay seed then triggers a reset. Map RNG always resets after the
  generator obtains map data. A reset preserves the call count.
* The roster accepts statuses 1 and 3. A major needs both civilization and
  leader. Other levels can lack a leader. The player manager rebuilds living
  and historical lists in allocation order, including teams for ever-living
  majors. Signals use a second configuration pass after waiting for AI jobs. The processor owns the turn fields and initial player flags.
* Start selection can reuse a location, capital, unit or configured position. Without a
  position it tries leader, civilization and then random starts of the
  correct level. Matches use ascending plot index and a
  gameplay RNG draw only for multiple candidates. Assigning a player replaces
  that plot's marker, updating both the configuration and the starting values.
  Validation checks all ordinary living players before initial grants. Team
  pairs are collected before any permanent alliance or visibility callback.
  The [contact manager](contact.md) on discovery handles both alliance
  changes and diplomatic visibility rechecks.
* The script path returns false on path, generation or placement failure.
  It restores the previous visibility setting and clears the generation flag
  on normal returns. Already-applied setup changes and draws persist.

## Player lookup and lifetime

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
fallback. The position setter filters
such IDs before any edit.

ID 64 has its own player and turn fields outside the scheduler. The
initialization parameters at `0x263d8b0` default the handicap to -1.
`GetScratchPlayer` selects ID 64 and sets the scratch flag. The branch
at `0x2b2f51e` bypasses both the alive write and the historical flag.
A forced refresh of an initialized scratch player still rebuilds lists,
initializes visibility and reports the player.

The manager exposes two 65-entry tables keyed by player ID. A free entry
is -1 in both. For an allocated player, `GetPlayerToID` holds that player's
ID and `GetPlayerToIndex` holds its physical slot. Allocation updates both
before creating components. Visibility uses the index table when the player
manager is initialized.

Each category uses one ordered ID
vector for the native ID and instance views. Resolve IDs with `GetPlayer`
when instance state is needed.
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
lists once at the end.

`InitializeCivilization`
returns immediately at `0x2b30eb0`. Both new-game setup and tribe
conversion follow that sequence around their existing era and control work.

The player lookup, life and team addresses also appear in the local
`c6-re/tools/linux/skip_turn_handler_query_audit.py` and
`unit_placement_audit.py`. The scratch, allocation and teardown branches
come from the pinned XP2 disassembly. The cached vectors and index table
also appear in `c6-re/tools/linux/combat_player_snapshot.py` and
`movement_alliance_layout_audit.py`.
It checks two cached sequences from `before-combat-players.json` and
four allocation indices from `before-metadata.json`. These snapshots
cover one initial roster.

## Agenda selection

Each agenda lists both exclusion directions and the indices of its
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

`Player::AddAgenda` checks exclusions before filling the first empty slot
or appending a pair. A duplicate before that slot rejects the insertion.
Success initializes the agenda, reports `0x7124e66b` and emits
`player_agenda_added` on the game.

## Boundaries

Effects are mandatory synchronous calls. The
`war` step represents reason 0x4396d725, historical agenda insertion uses
argument zero, and the player allocation report is 0x237ddda8. Initialization subscribes to revivals
before player creation. After map setup and script loading it installs
global defeats and checks each living player in allocation order. Reports and signals
can read the state at their call site. Preserve active container traversals
during callbacks.

Some player instance internals, non-default initialization parameters and
individual command and operation bodies are missing.

## Evidence

Control flow comes from static inspection of the pinned Linux XP2
`libGameCore_XP2.so` and local inventory. The XP2 virtual call at 0x2661396
resolves through relocation 0x3af9628 to 0x2d77d80. The boost call at
0x29f5787 resolves through 0x3abba80 to Reset at 0x2842200. In `lua-runtime-trace/base30-v6/trace.jsonl`,
events 990–994 show the two protected callbacks on the same thread, followed
by a zero-argument `GenerateMap` call. The trace does
not identify the reason the optional Lua function was skipped.
`native-arena-resident-start-positions/result.json` identifies two independent
placement failure checks.
