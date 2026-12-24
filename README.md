# c6-decomp

This repository reconstructs the simulation code in the Linux Gathering Storm
`libGameCore_XP2.so` as a C++17 static library. Clang 6 and libc++ 6 build the
library from recovered C++ and declarations generated from the game's DWARF
debug information. Some symbols are supplied by the game host at link time.

## Source tree

- [src/](src/) contains implementations and inline definitions, organized by
  C++ namespace. A `// Linux XP2 RVA 0x...` comment identifies the original
  address of a recovered function.
- [tests/](tests/) contains focused C++ tests. [tests/support/](tests/support/)
  provides host functions used only by the tests.
- [data/ports.tsv](data/ports.tsv) maps original addresses and symbols to
  source files. The `output` paths are relative to the repository root.
- [tools/reconstruction/](tools/reconstruction/) generates declarations,
  builds the library and compares machine code against XP2.
- [docs/](docs/) contains research notes, function records and scope decisions.

## Build and verify

Follow the [setup guide](tools/reconstruction/README.md) for the pinned image,
compiler, dependencies and generated headers. Reuse `target/cpp` for incremental
builds. From a configured checkout, run

~~~sh
cmake --build target/cpp
cmake --build target/cpp --target check_xp2
~~~

The default build produces `target/cpp/reconstruction/libxp2.a` and checks
the symbols in `data/ports.tsv`. To run a single test, use

~~~sh
python3 -B tools/reconstruction/check.py --test tests/GameCore/Player/PlayerGrants.cpp
~~~

The [machine-code comparison](tools/reconstruction/matching.md) uses a separate
Clang 6 build with the XP2 optimization and debug settings. To compare every
in-scope function, run

~~~sh
python3 -B tools/reconstruction/match.py --all --catalog -j 8
~~~
