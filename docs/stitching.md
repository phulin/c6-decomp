# Reconstructing XP2 functions

Use the same module path under `include`, `src` and `tests`. Follow the native
owner's namespace and class where possible. Use PascalCase for class and
topic files. For example, the game instance uses `GameCore/Game/Instance`
in all three trees. Declare XP2 types in their native namespaces and put
simulator helpers under `Simulation` with PascalCase namespace names. The
[runtime worklist](runtime_worklist.md) gives source and test homes from
pending/test markers or tagged partial definitions and their recorded checks.
For `scaffold=partial`, inspect the retained assembly and the limits listed in
the function record, such as [tree execution](functions/tree_execution.tsv).
Focused records live in [docs/functions](functions/README.md).

When a header is split by native owner, the [declaration map](scaffold_declarations.tsv)
records the original scaffold module, DWARF owner and exact new header path
without the extension. Source and test markers stay in the inventory module.
Keep each XP2 declaration marker with its declaration when implementing a method.

## Find and implement a function

1. Select a current candidate from the worklist. Use its source and test
   homes when present. For scaffold=missing rows, inspect the function record
   and search for an existing partial definition and retained listing before
   adding source or a test. Use the owner, method and DWARF indexes where a
   code home is still needed. Read the GNU objdump listing in an existing
   pending body or run python3 -B tools/xp2.py 0x....
2. Check XP2 DWARF ownership, inheritance and the existing declarations.
   Preserve native call boundaries when a callee is still pending. Inspect the
   callers and recorded evidence, and account for actor, mode and rule guards.
3. Implement the observed behavior and add direct C++ checks, including
   rejected operations where applicable. Declare functions in headers and
   put ordinary definitions in matching `.cpp` files. Keep templates,
   `constexpr` bodies and in-class defaults in headers when required.
   Put `// Linux XP2 RVA 0x...` immediately above every reconstructed
   definition, including overloads and definitions that remain in headers.
   Do not invent addresses for local helpers.
   Code reconstructed from the Linux Civ6 executable, which XP2 imports from,
   uses `// Linux Civ6 VA 0x...` instead (see [host code](#host-code)).
4. Remove the pending listing and markers when the function is complete. For
   partial work, retain pending status and document the missing branches and
   limits in its function record. Keep original-engine comparisons,
   archived captures and computed C++ checks clearly distinguished.

The focused [function records](functions/README.md) connect addresses,
implementations, checks and limitations. For shared generic code, consult the
matching guide under docs/templates; its marker and assembly checks cover the
named instantiations, not every gameplay caller or binary layout.

## Audit and checks

Reuse the checkout's persistent `target/cpp` Ninja build without cleaning.
Configure it in place only on first use or when settings need to change.
Test only with incremental, unoptimized builds. Release and other optimized
configurations are excluded from testing. Production settings remain separate.

~~~sh
cmake -S . -B target/cpp -G Ninja -DCMAKE_BUILD_TYPE=Debug -DC6_CHECKS=ON \
  -DCMAKE_CXX_FLAGS_DEBUG="-O0 -g0" -DCMAKE_INTERPROCEDURAL_OPTIMIZATION=OFF
~~~

Before handing off, each worker must build the affected targets incrementally
in their own worktree and run the focused tests there. Report the targets and
results. During integration, reuse passing results unless integration changes
warrant a rerun. Optional `-O0 -fsyntax-only` checks with local headers
supplement the required build and tests. For combat, run

~~~sh
cmake --build target/cpp -j 8 --target check_combat
cargo nextest run --locked -E 'test(=combat)'
~~~

Keep code generation tools that require optimization separate from routine
tests. After updating markers or records, run the address and retained
assembly audits.

~~~sh
python3 -B tools/stitch_audit.py
python3 -B tools/inline_assembly.py
python3 -B tools/host_audit.py
~~~

## Host code

libGameCore_XP2.so imports about 420 functions from the Linux Civ6
executable (`../c6-assets-linux/Civ6`, SHA-256
`106d4986567cf60aad787dfac990d089e41775e04b5f40e073f59a3a8ffe74f4`). Among them
are typed variants, CRC, jobs, strings and the Lua VM. The executable is
`ET_EXEC` at base `0x400000`, so its addresses are virtual addresses, not
RVAs. When a definition reconstructs a host function:

- Put `// Linux Civ6 VA 0x...` immediately above it. The tag line holds only
  addresses, separated by `and`, commas or `->` for tail calls. Put any
  description on the lines below it.
- Tag only function entries that have a dynamic symbol in the executable. The
  executable is stripped, so cite local functions and mid-function addresses
  in prose as `Civ6 VA 0x...`.
- Do not use the XP2 tag, pending markers or function records for host code.
  The stitch audit classifies only the XP2 image.

`python3 -B tools/host_audit.py` checks the executable's hash, resolves each
tagged address to its symbol and writes `target/graph/host.tsv`. It also
rejects older spellings such as `// Civ6 0x...` and `Linux Civ6 host 0x...`.

The executable also statically links SQLite 3.18.0, and `cmake/SQLite.cmake`
builds that same amalgamation with the executable's compile options.
Queries without `ORDER BY` return rows in an order chosen by the query planner,
so never link a different SQLite.

The stitch audit checks source locations, markers, provenance and import
decisions. Run `python3 -B tools/stitch_audit.py --all-problems` to see
diagnostics beyond the first 100. The [import findings](scaffold_import.tsv) preserve the
original paths at commit `b204c9524`. Look up the address in
[implementation sites](scaffold_tags.tsv) for current paths.
The inline assembly audit checks retained listings and template
coverage against the pinned image and local indexes. Their inputs include
DWARF, GNU objdump and graph caches; see the relevant guide under
docs/templates for family-specific commands and limits. After regenerating
the [graph](graph.md), python3 -B tools/classes.py refreshes the DWARF and
method indexes against the pinned image. Its --render-only option reuses
existing local inputs.
