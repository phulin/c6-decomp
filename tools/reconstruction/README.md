# Reconstructing the XP2 library

Run `python3 -B tools/reconstruct.py -j 4` from the repository root. This writes
generated headers, audits and staged definitions under `target/reconstruction`.
Clang 6 compiles the installed sources into `target/cpp/reconstruction/libxp2.a`
using C++17 and libc++ 6 with optimization disabled.

Use the [pinned game image and graph](../../docs/graph.md), the existing
`target/classes` indexes from `python3 -B tools/classes.py`, and the persistent
[Debug Ninja configuration](../../AGENTS.md). The tools use Python 3.12,
LLVM 18 development files, libclang 18, GNU binutils and the
[isolated Clang 6 compiler](clang6.md). Set up the compiler once per checkout
with `tools/reconstruction/clang6.sh --setup`. Then run
`python3 -B tools/reconstruction/eastl_flags.py` to install the pinned EASTL headers and runtime sources.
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

## Native builds and migration

For a header-only setup run
`python3 -B tools/reconstruct.py --headers-only --standalone --strict-layout -j 6`.
Generated files belong under `target/reconstruction`. Change the generator
or the host declarations when a declaration needs correction.

Run `cmake --build target/cpp --target xp2` to compile all of `native/src`
and verify every strong linkage listed in `native/ports.tsv`. The
`check_xp2` target also links and runs all native tests. For a focused test,
run `python3 -B tools/reconstruction/check.py --test native/tests/Example.cpp`
with the actual test path. Use `--tests` to select all tests. Include the
corresponding `.inl` definitions where a translation unit instantiates
templates. `instantiate.py` generates explicit instantiations from DWARF
under `target/cpp/reconstruction`, including factory registrations, signals,
cache nodes, gossip and definition collections. It creates no startup objects.
Check for missing includes hidden by source batches with
`python3 -B tools/reconstruction/standalone.py --sources -j 6`.
Use `python3 -B tools/rebuild_cost.py --native` for this Ninja log.

To refresh the source audit and candidate list with unchanged indexes, run
`python3 -B tools/reconstruct.py --reuse-dwarf --source-ast target/reconstruction/source-ast -j 6`.
Omit the reuse options when their inputs have changed. With a current
audit, `python3 -B tools/reconstruction/migrate.py -j 6` stages additional
definitions under `migration`. Use `--owners '^GameCore::City::'` to restrict
the run and write to `filtered`. Inspect the decision log `ports.jsonl` and
candidate sources there. Use `--install` to add accepted definitions.
The installed tree remains the source of truth for manually migrated methods.

### Replacing simulator dependencies

After refreshing the source audit and running `progress.py`, use the family rules
on the remaining compatible signatures.

~~~sh
python3 -B tools/reconstruction/transform.py --preview
python3 -B tools/reconstruction/transform.py --owners '^GameEffects::Objects::' -j 4
python3 -B tools/reconstruction/transform.py --install -j 4
python3 -B tools/reconstruction/transform.py --replay
~~~

The preview writes decisions and staged sources under `target/reconstruction/transform`.
Use `ports.jsonl` to identify files in the current run. Earlier files can remain on
disk. The `worklist.tsv` report groups skipped methods by owner. Instruction and
indirect call or jump counts come from the original GNU listing. Short functions
can still require manual work, especially when the indirect target is unknown.

Each rule takes one audited method, its source body and the pinned instruction
sequence. It returns a rule name, a native body and required includes, or
declines the method. The driver restores the DWARF signature, preserves source
parameter names and skips ambiguous, partial or already installed definitions.
A nested address may represent a callback that needs separate handling.
Use the installed archive and focused tests after publication, then refresh
the progress report. Replay regenerates bodies marked `transform` in the manifest
and checks them against the installed method at each address. It leaves the
source tree untouched. A successful replay establishes reproducibility only.

### Accessors and streams

Run `python3 -B tools/reconstruction/member_access.py -j 6` to recover simple
accessors that depend on simulator types or have different field names.
It checks the full original leaf body, declaration, symbol, field type and
DWARF offset, including the inner offset for tracked values. It stages
results under `accessors` and verifies the candidate archive. Use `--owners`
to restrict the pass and `--install` to publish verified results. Check
the installed library and individual source files after adding methods.
For containers with type-dependent operations the generator records only
observed member signatures in `generated/member-instances.jsonl`.

The stream pass in `tools/reconstruction/stream_operators.py` handles
straight-line member transfers, fixed versions, reads and writes delegated
to the owner, and selected enum conversions. Run with `--infer-friends`
to review nonpublic access under `stream-operators/friends.tsv`. Merge any
confirmed new entries into `tools/reconstruction/stream_friends.tsv` and
regenerate declarations before using `--install`. The generator uses the
original overload signature and checks that the named members still exist.

After a successful build, run `python3 -B tools/reconstruction/progress.py`.
It checks the archive against the pinned ELF and writes `progress/addresses.tsv`,
`progress/remaining.tsv` and `progress/summary.json`. Add `--register` to
record newly confirmed strong symbols in the manifest. Use the `native`
and `header` columns to recover original names when the simulator used a
different owner. The `implicit_linkage` column identifies compiler-generated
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
`ports/ports.jsonl`. The migration tool considers these
verified leaves alongside the source audit and skips installed addresses. Remaining externals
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
