# Gameplay scripts without Lua

The expansion loads one gameplay script, `DLC/Expansion2/Scripts/WorldCongress.lua`.
[WorldCongress.cpp](../src/Host/Scripting/WorldCongress.cpp) translates
it: `CanUseResolutions` and the 19 `WC_Validate*` handlers.
[WorldCongressGame.cpp](../src/Host/Scripting/WorldCongressGame.cpp)
provides the game state through the same GameCore calls as the bound Lua
methods. This is host code and has no XP2 address.

The native archive includes the C++ translations and their game adapters.
The Linux and Windows binary comparisons cover the game code that calls
Lua. The translations have no corresponding functions in those binaries.

Run the translation tests together without building the whole game.

~~~sh
python3 -B tools/reconstruction/check.py \
  --test tests/Host/Scripting/WorldCongress.cpp \
  --test tests/Host/Scripting/Maps/Pangaea.cpp
~~~

## The C6_NATIVE_SCRIPTS switch

By default the native sources keep the XP2 bodies, which reach the script
through `IScriptSystem1::CallProcessor`. Define `C6_NATIVE_SCRIPTS` to call
the translation directly instead. The switch changes four methods:

* `Scripting::Manager::LoadGameplayScripts` (`0x2d4d1e0`) loads the script
  and replaces any earlier copy. `Uninitialize` (`0x2d4d0c0`) frees it. That
  covers `ShutdownGame`, `Initialize` and the destructor, the same lifetime
  as the Lua states, so the script's caches do not leak across games.
* `Congress::Manager::OnNewPhaseStarted` (`0x2c4b460`) passes the
  era-eligible resolution hashes to `CanUseResolutions`.
* `Congress::Resolution::FindResolutionOptions` (`0x2c56970`) passes each
  voter's target hashes to the handler named by `GetValidationLua()`.

In XP2, `CallProcessor` succeeds whenever a handler runs, even one that
leaves the list unchanged, and GameCore then stores the returned list. The
direct calls match this. With a script loaded, a handler result of `nullopt`
stores the input list. This replaces the all-true resolution mask with the
era-eligible list, and rewrites the targets by hash. Without a loaded
script, or for a validator the script does not handle, the mask stays
all-true and the targets are not rewritten.

Without the switch, the build is unchanged. The edited objects are
byte-identical to those built before the change.

With the switch, the other script dispatch sites are left unchanged. These
include operation targets, behavior-tree conditions and `ExecuteScript`.
No script implements their hooks, so a host without a script system
behaves as if no handler exists.

## Translation notes

* Lists stored in script globals are cached until the script is freed,
  even when empty. The policy, player and great person lists, the district
  era check and resolution admission are recomputed on each call.
* A handler that returns early or raises a Lua error produces `nullopt`.
  Examples are `WC_Validate_GreatWorkObjects`, `WC_Validate_Patronage`
  without a game, and a missing era or prerequisite row in
  `WC_Validate_UrbanDevelopment`.
* The XP2 `Resources` table has no `PowerProvided` column. The script
  therefore compares nil with zero, and `WC_Validate_PowerResourceBan`
  keeps every `Resource_Consumption` resource that has a `Resources` row.
* The policy queries receive row hashes cast to `PolicyTypes`, as
  `Lua::Args::toValue` does. `WC_Validate_PolicyTreaty` assigns an empty list
  for a player without a culture. The met-player handlers raise for an
  invalid voter once an alive major is reached.
* XP2 never emits `Resource_Consumption::GetResourceType` or the
  `Government_SlotCount` type getters. The adapter finds consumed resources
  by `GetResourceTypeHash` instead. It reads each government's slot types
  through `GetGovernmentSlotsReference` and `GetSlotReference`, as
  `Player::Culture::BuildSlots` (`0x2a74960`) does.
  `UnitOperation::GetCategoryInUI` has no compiled equivalent. It is
  defined in `UnitOperation.cpp` and marked as having no XP2 copy.
* The script's `print` at load is not reproduced. The script is always
  loaded, because this library is the expansion ruleset.

Run `python3 -B tools/reconstruction/check.py --test tests/Host/Scripting/WorldCongress.cpp`.
The test runs every handler against a synthetic game. The adapter and the
switched methods compile, and their symbols resolve against the archive.
No test runs them against a live game.

## The Pangaea map script

[Host/Scripting/Maps](../src/Host/Scripting/Maps/Pangaea.hpp)
translates `DLC/Expansion2/Maps/Pangaea.lua` and the utility scripts it
includes. `NativeGame.cpp` makes the same GameCore calls as the Lua bindings
and reads the rules from the gameplay database.

With `C6_NATIVE_SCRIPTS`, `Map::Generator` (`0x2d018a0`) loads no script when
the map script is named `Pangaea.lua`, and `GenerateRandomMap` (`0x2d01c30`)
calls the translation. The base game's script has the same name, but this
library is the expansion ruleset. Other map scripts, including
`SetDefaultAssignedStartingPlots.lua`, still need Lua.

The game's Lua is HavokScript, and three of its habits change the map:

* `table.sort` is not stable. `HavokScript.hpp` follows its algorithm, since
  the order of equal scores decides placement.
* `pairs` visits integer keys by hash slot.
* `ipairs` (`LuaScriptSystem::pGlobal_ipairs`, `0x3bfe6a0` in the executable)
  starts at index 0 when the table has one.

The scripts also compare resource indices with hashes in several places. The
translation keeps the results, which a comment at each place explains.

## Comparing maps with the stock library

~~~sh
python3 -B tools/maptrace/run.py --output /new/directory --cases 16
~~~

This starts the pinned game once with an `LD_AUDIT` library. Just before map
generation it forks a Lua child and a C++ child for each case, so both begin
from the same state. The C++ is a separate library that calls the stock
`libGameCore_XP2.so`, not the reconstruction. Each child records its random
draws, the calls which change the map, and every plot at the end. The tool
prints the first difference for each case and exits 1 if there is any. A
crash in the C++ is reported with its offsets.

The first case is the fixture's own game. The rest vary the seed and the map
options. `--map-size` changes the size and `--only` runs named cases. A run
takes a little over a minute, mostly spent by `benchmark.py` in
`c6-native-arena` checking its inputs.

The fixture has two major civilizations, America and Japan, and no city
states. The comparison therefore does not cover minor civilization starts,
ocean starts, excluded natural wonders or other civilizations' start biases.
