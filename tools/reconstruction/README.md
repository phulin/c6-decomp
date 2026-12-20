# Reconstructing the XP2 library

Run `python3 -B tools/reconstruct.py -j 4` from the repository root. This writes
generated headers, audits and staged definitions under `target/reconstruction`.
Clang 6 compiles the staged sources into `target/cpp/reconstruction/libxp2.a`
using C++17 and libc++ 6 with optimization disabled.

Use the [pinned game image and graph](../../docs/graph.md), the existing
`target/classes` indexes from `python3 -B tools/classes.py`, and the persistent
[Debug Ninja configuration](../../AGENTS.md). The tools use Python 3.12,
LLVM 18 development files, libclang 18, GNU binutils and the
[isolated Clang 6 compiler](clang6.md). Set up the compiler once per checkout
with `tools/reconstruction/clang6.sh --setup`. Then run
`python3 -B tools/reconstruction/eastl_flags.py` to install pinned EASTL headers.
The extractor and AST reader are host tools. The generated C++ is checked by the actual target compiler.

## Development

* `--headers-only` stops after checking generated declarations and measuring
  layouts. Add `--standalone` to check each header as a separate translation unit.
* `--reuse-dwarf` reuses the expanded DWARF index. Extract again after changing
  the reader. Use `--source-ast target/reconstruction/source-ast` only while the
  production sources, build inputs and indexer are unchanged.
* `--strict-layout` makes measured layout differences fail the command.
  Missing compiler output, a missing declaration marker on a mapped method,
  unclassified record omissions, compiler errors and missing or duplicate
  expected archive symbols always fail.
* Run `python3 -B -m unittest discover -s tools/reconstruction` for tool tests.
  Tests depending on local evidence require the generated indexes and dumps.

Use `python3 -B tools/reconstruction/check.py --test native/tests/Example.cpp`
for one native test, or `--tests` for all of them. The incremental build compiles
ordinary definitions under `native/src` and can also include the staged methods
with `--ports target/reconstruction/ports`. Include template definitions from
the corresponding `.inl` files in translation units that instantiate them.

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
inventory. `audit` compares the existing simulator's definitions and tracks
Simulation dependencies. Each directory contains a summary, per-owner facts
and per-method results. A matching declaration does not establish behavior.

[Port staging](port.md) logs each accepted and rejected method in
`ports/ports.jsonl`. The compiler consumes the listed sources and the
symbol check compares their exports to the pinned image. Remaining externals
can be unresolved in a static archive. Linking, runtime behavior and matching
the original machine code are separate checks.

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
