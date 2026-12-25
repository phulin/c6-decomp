# Standalone harness

Runs the reconstructed GameCore without any original binary. `Civ6` normally
supplies GameCore with strings, clocks, locks, streams, the database and other
services. This directory supplies them instead.

- `host/` holds services decompiled from `Civ6`. Each definition carries a
  `// Linux Civ6 VA 0x...` tag and must compile to the same machine code.
- `Standins.cpp` holds small replacements for third-party layers such as SDL.
  They are not decompiled.
- `Engine.cpp` stands in for the game engine: files, logs, settings and scripts.
- `main.cpp` runs a game: `c6 GAMEPLAY.sqlite CONFIGURATION.sqlite SETTINGS TRACE`.
  It takes the two rules databases and the settings of a recorded game, and
  writes the trace. `Settings.cpp` reads the settings.
- `Trace.cpp` writes each random draw in the format of
  `tools/gametrace/audit.c`, which records the original game. The two traces of
  the same settings can be compared line by line.
- `link.py` links everything. Functions still missing become stubs that stop
  the program and print their name. `--partial` also stubs missing data.
- `disabled.txt` lists functions that only watch the game, such as achievements,
  statistics, gossip and log text. The harness makes them return at once.

Reading and writing saved games is left out. So are native major-civ AI and
game modes.

~~~sh
python3 -B harness/match_host.py            # compare host/ with Civ6
python3 -B harness/match_host.py --diff 3 harness/host/Platform/String.cpp
python3 -B harness/link.py --partial        # writes target/cpp/harness/c6
~~~

`Civ6` was built with Clang 6 at two levels. Platform, Math, Crypto, Path,
Serialization, String, AutoArchive, Database, ASL and the Windows layer use `-Os`. Data,
Localization and a few files listed in `match_host.py` use the same `-O1`
settings as XP2. `match_host.py` picks the level by folder.

Six functions do the same work with slightly different instructions:
`JobManager::SpawnList`, `Database::Hash`, `Connection::ExecuteMultiple`,
`Connection::QuerySQL`, `Platform::Realloc` and `Platform::ReallocAligned`.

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
