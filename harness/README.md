# Standalone harness

Runs the reconstructed GameCore without any original binary. `Civ6` normally
supplies GameCore with strings, clocks, locks, streams, the database and other
services. This directory supplies them instead.

- `host/` holds services decompiled from `Civ6`. Each definition carries a
  `// Linux Civ6 VA 0x...` tag and must compile to the same machine code.
- `Standins.cpp` holds small replacements for third-party layers such as SDL.
  They are not decompiled.
- `link.py` links everything. Functions still missing become stubs that stop
  the program and print their name. `--partial` also stubs missing data.

~~~sh
python3 -B harness/match_host.py            # compare host/ with Civ6
python3 -B harness/match_host.py --diff 3 harness/host/Platform/String.cpp
python3 -B harness/link.py --partial        # writes target/cpp/harness/c6
~~~

`Civ6` was built with Clang 6 at two levels. Platform, Math, Crypto, Path,
Serialization and the Windows layer use `-Os`. Data, String and Localization
use the same `-O1` settings as XP2. `match_host.py` picks the level by folder.
