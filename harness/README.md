# Standalone harness

Runs the reconstructed GameCore without any original binary. `Civ6` normally
supplies GameCore with strings, clocks, locks, streams, the database and other
services. This directory supplies them instead.

- `host/` holds services decompiled from `Civ6`. Each definition carries a
  `// Linux Civ6 VA 0x...` tag and must compile to the same machine code.
- `Standins.cpp` holds small replacements for third-party layers such as SDL.
  They are not decompiled.
- `Engine.cpp` stands in for the game engine: files, logs, settings and scripts.
- `main.cpp` runs a game:
  `c6 GAMEPLAY.sqlite CONFIGURATION.sqlite SETTINGS TRACE TURNS SEED [POLICIES]`.
  It takes the two rules databases and the settings of a recorded game, and
  writes the trace. `Settings.cpp` reads the settings.
- `play/` plays the turns. A `Policy` decides for every major civilization.
  `RandomPolicy` picks among legal orders. `DecisionPolicy` lists the legal
  answers to each decision and lets a policy from `policies/` choose. This code uses GameCore's own
  classes and is also built into a plugin for the original game, so both sides
  get the same orders. Orders and turn ends are sent as GameCore messages, the
  way Civ6 sends them. In the original, Civ6's own `GameCoreController` updates
  the game. `State.cpp` writes the state of the game.
- `Trace.cpp` writes each random draw in the format of
  `tools/gametrace/audit.c`, which records the original game. The two traces of
  the same settings can be compared line by line.
- `link.py` links everything. Functions still missing become stubs that stop
  the program and print their name. `--partial` also stubs missing data.
  The only ones left are the script engine's own (`lua_*`, `hks_*`), which the
  harness never calls.
- `disabled.txt` lists the few host functions it turns off: sending usage
  reports, composing text for players and printing property maps.
- Library functions the harness skips keep their real code behind
  `#ifndef C6_HEADLESS`: achievements, gossip and log text, for example. Native
  scripts are behind `C6_NATIVE_SCRIPTS`. `link.py` sets both names.

~~~sh
python3 -B harness/match_host.py            # compare host/ with Civ6
python3 -B harness/match_host.py --diff 3 harness/host/Platform/String.cpp
python3 -B harness/link.py --partial        # writes target/cpp/harness/c6
~~~

`Civ6` was built with Clang 6 at two levels. Platform, Math, Crypto, Path,
Serialization, String, AutoArchive, Database, ASL and the Windows layer use `-Os`. Data,
Localization and a few files listed in `match_host.py` use the same `-O1`
settings as XP2. `match_host.py` picks the level by folder.

In XP2, `Messages::UnitOperation::DebugPrintBody` and
`SharedParameters::SingleUnit::toString`, which only write log text, use
different registers.

Six functions do the same work with slightly different instructions:
`JobManager::SpawnList`, `Database::Hash`, `Connection::ExecuteMultiple`,
`Connection::QuerySQL`, `Platform::Realloc` and `Platform::ReallocAligned`.

Matching compares code only. After linking, `python3 harness/globals.py
ORIGINAL.so` compares the starting values of global variables.

The library is normally built without optimization. To measure speed, build a
separate optimized copy:

~~~sh
C6_OBJECT_FLAGS="-O2 -g1 -fno-strict-aliasing" \
  python3 -B tools/reconstruction/check.py --build target/cpp-profile -j 8
python3 -B harness/link.py --partial --build target/cpp-profile
~~~

## Comparing with the original game

Both sides write one line for each random draw, order and update. After each
player's turn and at each new turn they also write every player, city, district
and unit, and each map tile that changed. The same settings and seed must give
the same lines.

`tools/gametrace/plugin.py LIBRARY FOLDER` builds `audit.so` and `play.so` for
the original. The arena then needs `C6_ARENA_LUA_TRACE_AUDIT=audit.so`,
`C6_ARENA_POLICY_LIBRARY=play.so` and an output file. A line such as
`policies science` in `<output>.config` picks who plays. The output also gets the
game's settings in `<output>.setup`, which `c6` takes as SETTINGS. Remove the
original's first line, `started`, before comparing.

The original is slow, so keep what it records:

~~~sh
python3 tools/gametrace/games.py save NAME LOG RULES TURNS SEED
python3 tools/gametrace/games.py check
~~~

`check` replays every kept game at once on the optimized copy described above,
and stops each at its first different line. Record again only to cover something
new, or after changing the policy or the trace itself. `--binary
target/cpp/harness/c6` replays on the ordinary build, which is slower.

## SQLite

`Civ6` contains SQLite 3.18.0. `sqlite.py` downloads that release from
sqlite.org, checks its hash and builds it. `host/Database` is the layer above
it. Custom SQL functions, memory statistics and foreign key checks are left out.

## Threading Building Blocks

`JobManager` runs its jobs on Intel TBB. `tbb.py` downloads the public 4.3
update 6 source from Debian's archive, checks its hash and builds it. `Civ6`
ships a modified copy with four extra `task_arena` functions, so `tbb.py` adds
equivalents. Those four, and TBB itself, are not compared with `Civ6`.

## Text

`host/Localization` covers the text class and its arguments. Looking up
translations, plural forms and ICU formatting are not decompiled. Texts show as
their keys instead.

## Policies

`policies/` holds C++ versions of c6-arena's Lua policies. They answer a
`Decision`, which names no GameCore type. `python3 tools/policies/compare.py
science [decisions.jsonl]` checks that they answer as the Lua does.

POLICIES names one policy for each civilization in turn, split by commas:
`science`, `peaceful`, `settle`, `any` or `heuristic`. The last one also plays the rest.
`random`, the default, is `RandomPolicy` for everyone. To add a policy, derive
from `Policies::Policy` and name it in `play/DecisionPolicy.cpp`.

### The heuristic strategy

`policies/heuristic/` is a C++ version of c6-sim's heuristic policy. It scouts,
settles, builds, trades, defends and fights wars in the Ancient and Classical
eras. It asks about the game through `Heuristic::View`, which names no GameCore
type. `play/HeuristicView.cpp` answers from GameCore as the player may see it,
and carries out the orders. `science` answers what the strategy does not cover:
beliefs, governors, great people, envoys and commemorations.

A player denounces the rival it plans to attack. It declares a formal war if the
denouncement is old enough by the time its troops are ready, and otherwise a
surprise war. An offer of peace stands for one turn. A `heuristic` player must
accept it. Great people, religious units and spies stay where they are.

The strategy rarely attacks. It first wants enough troops near each of its
cities to hold them.

To check the strategy against the Rust, apply `tools/policies/heuristic.patch` to
a copy of c6-sim at commit 12fb1f8d. Build `tools/policies/heuristic.cpp` with
the files in `policies/heuristic/` and name the program in `C6_BRIDGE`. Then
c6-sim's `bridge` example and its heuristic tests ask it for each order too, and
stop at the first difference.

`DecisionPolicy` does not yet offer deals, World Congress votes, spy missions,
changes to a full build queue, or worked tiles. It leaves unknown the facts it
does not work out, such as expected damage and the yield of an improvement.
