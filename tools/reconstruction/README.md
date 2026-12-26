# Reconstructing the XP2 library

The library uses Clang 6, libc++ 6 and C++17. Builds and tests use `-O0 -g0`.
Machine-code comparisons have a [separate configuration](matching.md).

## First build

Run from the repository root. The extractor reads the
[pinned XP2 image](../../HANDOFF.md#evidence-and-local-research) at
`../c6-assets-linux/libGameCore_XP2.so`. Use Python 3.12, CMake, Ninja,
GNU binutils, LLVM 18 development files and the
[isolated Clang 6 compiler](clang6.md).

~~~sh
cmake -S . -B target/cpp -G Ninja -DCMAKE_BUILD_TYPE=Debug -DC6_CHECKS=ON \
  -DCMAKE_CXX_FLAGS_DEBUG="-O0 -g0" -DCMAKE_INTERPROCEDURAL_OPTIMIZATION=OFF
tools/reconstruction/clang6.sh --setup
python3 -B tools/reconstruction/eastl_flags.py
python3 -B tools/classes.py --reconstruction
python3 -B tools/reconstruction/generate.py
cmake --build target/cpp
~~~

CMake fetches EABase. For offline builds, set `FETCHCONTENT_SOURCE_DIR_EABASE`
to the unpacked source directory. The EASTL installer uses its own pinned
archive and applies the XP2 layout adjustments under `target/reconstruction`.
Generated headers go in `target/reconstruction/generated/include`. Edit the
generator or its inputs when a declaration needs correction.

## Incremental builds and tests

The default `xp2` target compiles [src/](../../src/) into
`target/cpp/reconstruction/libxp2.a`. It verifies the expected strong and
weak symbols listed in [data/ports.tsv](../../data/ports.tsv). Manifest paths
are relative to the repository root. Keep the same `target/cpp` directory
for subsequent builds.

~~~sh
cmake --build target/cpp --target check_xp2
python3 -B tools/reconstruction/check.py --test tests/GameCore/Player/PlayerGrants.cpp
python3 -B tools/rebuild_cost.py --native
~~~

`check_xp2` links and runs all tests. Use `--test` for an individual test.
Files in `tests/support/` supply host functions to the test executables only.
For the Python tool tests, run
`python3 -B -m unittest discover -s tools/reconstruction`. Some tests need the
local indexes and an explicit `C6_CLANG6_ROOT`.

Include the corresponding `.inl` definitions in each translation unit that
instantiates templates. `instantiate.py` generates explicit instantiations
from DWARF under `target/cpp/reconstruction`, including factory registrations,
signals, cache nodes, gossip and definition collections. Check for missing
includes hidden by source batches with
`python3 -B tools/reconstruction/standalone.py --sources -j 6`.

## Declaration and symbol audits

For the full audit, install libclang 18 and prepare the
[game graph](../../docs/graph.md#reproduce-and-inspect) and class index with
`python3 -B tools/classes.py`. Then run

~~~sh
python3 -B tools/reconstruct.py --reuse-dwarf -j 4
~~~

This regenerates headers, builds the archive, checks layouts, indexes the
generated declarations and checks the symbols against the original image.
Omit `--reuse-dwarf` to refresh the expanded DWARF extraction. Use
`--headers-only` to skip the archive and its checks, `--standalone` to check
every generated header separately and `--strict-layout` to fail on measured
layout differences.

Run `python3 -B tools/reconstruction/ast_index.py --file src/GameCore/City/Growth.cpp
--out target/reconstruction/growth-ast` to inspect one file. Without `--file`
or `--umbrella`, the indexer reads the source batches and individual files
from the configured XP2 build.

After a successful build, run `python3 -B tools/reconstruction/progress.py`.
It checks the archive against the pinned ELF and writes `progress/addresses.tsv`,
`progress/remaining.tsv` and `progress/summary.json`. Add `--register` to
record newly confirmed strong symbols in the manifest. Use the `native`
and `header` columns to find original names and owning declarations. The `implicit_linkage` column identifies compiler-generated
methods emitted by Clang at the same symbol as the original address. These
remain separate from the source count. Add
`--pair-destructors` to annotate alternate destructor entry points when the
original and rebuilt symbols identify one tagged definition. Rebuild after
installation or registration. `specials.py --probe` can identify implicit
special members. Probe-only symbols never enter the library.

Some exported XP2 special members only have callers outside the retained
gameplay code. For those entries, `render.exported_members` declares the
methods and the owning `.inl` files default them out of class. Clang 6 needs
`[[gnu::used]]` on these inline definitions to emit the original weak symbols
without a caller. The generated headers keep the companion copy and move
operations. The full comparison checks each exported body and its relocations.
A default constructor defined this way is user-provided in C++17. Its body
performs XP2's default initialization, so callers must initialize scalar fields
before reading them, even with empty braces.

## Matching machine code

[Compare individual XP2 functions and calibrate compiler options](matching.md)
with `python3 -B tools/reconstruction/match.py 0x2bbaa50`. This uses a separate
incremental code generation step and leaves the native test settings unchanged.

The matcher does not look at what text says. After a build, run
`python3 -B tools/reconstruction/match_text.py` to list functions whose text
the original lacks. Functions that use a table of text can be listed wrongly.

## Reading the results

`generated/include/XP2.hpp` includes all generated declarations. Use each
owner's own header in source files. The dependency graph and original
file locations are in `generated/declarations.jsonl`. Inferred host declarations
live under `tools/reconstruction/host`. The partial IStream interface supports
its complete nested ReadRequest type. Its own size remains unknown. XP2's ASL
hash tables have storage declarations only.

`generated/coverage.jsonl` assigns each complete record to its header or gives
an exclusion reason. `generated/instances.jsonl` maps template observations
to their families. `generated/issues.jsonl` lists inference decisions and
limits. The generator checks that the expected headers retain the observed
addresses for non-artificial methods. An address marker alone says nothing
about implementation or correctness.

`layout/layouts.jsonl` compares Clang 6 object sizes, field and base offsets,
bit widths and vptr locations against DWARF for top-level non-template records.
Unmeasured virtual base locations remain unverified.

`native-audit` compares generated declarations with the original method
inventory. It contains a summary, per-owner facts and per-method results.
The library builds directly from `src/`. The [source staging tools](port.md)
are optional.

## Namespace functions

After refreshing DWARF, use `python3 -B tools/reconstruction/generate.py` to
include free functions in the declaration tree. Include
`GameCore/Definitions/Functions.hpp`, `Serialization/Functions.hpp` or the
corresponding namespace header. Global overloads live in `Functions.hpp`.
Run `python3 -B tools/reconstruction/standalone.py --functions-only` to check
these headers independently.

The extractor groups external subprograms by linkage in
`target/reconstruction/free-functions.jsonl`. The generated copy records
each header or an omission reason. A template instantiation does not identify
the primary template's parameter pattern. These instances, inaccessible nested
types and functions without known addresses stay in the index. Separate
`functions.jsonl` records inferred from typed template arguments still supply
the individual headers needed by class declarations.
