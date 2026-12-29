# c6-decomp

This project reconstructs the Gathering Storm XP2 simulation in C++17.
The shared sources build with Clang 6 on Linux and Visual Studio 2015 on
Windows. The Windows comparison targets the 2024 XP2 DLL.

## Source tree

- [src/Civ6](src/Civ6) and [src/CivTech](src/CivTech) follow the original
  paths recorded in Linux debug information. A `.parts` directory holds
  fragments that still need separate compilation or include order.
- [src/Reconstruction](src/Reconstruction) contains compatibility code and
  declarations without a single confirmed source location. [src/au](src/au)
  contains the per-source include lists. [src/Host](src/Host) supplies
  Windows host implementations.
- [data/ports.tsv](data/ports.tsv) maps Linux addresses and symbols to the
  current files. [data/xp2/source-layout.tsv](data/xp2/source-layout.tsv)
  records the old paths, new paths and evidence for each move.
- [tests](tests) contains native tests and [tests/xp2](tests/xp2) contains
  cross-platform and comparison tests.

## Build and check

Follow the [build guide](tools/reconstruction/README.md) for the native
Debug build. The [XP2 guide](tools/xp2/README.md) covers the optimized
builds, single-file checks and regression reports for both platforms.

~~~sh
python3 -B tools/reconstruction/check.py --test tests/GameCore/Player/PlayerGrants.cpp
python3 -B tools/xp2/xp2.py test
~~~
