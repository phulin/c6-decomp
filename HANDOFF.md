# Project handoff

## Scope

Reconstruct gameplay behavior from the pinned Linux Gathering Storm XP2 build
as a standalone C++20 simulator. Preserve native ownership, types, numeric
widths, rounding, ordered state changes and gameplay RNG. Use DWARF for
ownership, signatures and inheritance. Supply major-civilization choices and
orders externally. Exclude UI, graphics and presentation. Do not add older
build support, save migrations or backwards compatibility. The production
target must remain C++ only; Cargo is a launcher for the C++ checks.

Target identity: Steam build 15296837, Aspyr 1.0.12.9, changelist 363760.
The supplied Linux research workspace is /home/phulin/c6-re;
the pinned library is ../c6-assets-linux/libGameCore_XP2.so.

## Source map and current records

The tree mirrors namespaces across include, src and tests. XP2-shaped shared
code is under GameCore, GameEffects, Hex and related namespaces. Simulator
components and integrations are under c6. The current address queue is
docs/runtime_worklist.tsv; regenerate it from its audit inputs instead of
copying totals from older analysis. docs/functions/*.tsv connect native
addresses to implementations, direct checks and known limits. The docs under
docs/templates describe the imported generic C++ families and their evidence.

For behavior already reconstructed, read the focused page in docs/ and its
function records. Keep major-civilization decisions externally supplied.
Barbarian and city-state turns are in docs/npc.md.

## Reconstruct a native function

1. Select a current candidate from docs/runtime_worklist.tsv. Read its
   evidence and owner/method fields, and use source and test homes when present.
   scaffold=missing means the queue found no standard pending/test marker homes.
   Its current behavior-tree candidates are partial C++ implementations with
   retained assembly, recorded in docs/functions/tree_execution.tsv. Check
   equivalent behavior and the original caller before adding a method.
2. Where a pending scaffold exists, match its RVA in include, src and tests.
   Otherwise inspect the function record and use owner/method and DWARF indexes
   if code still needs a home. Read the GNU objdump listing in a pending body
   or run python3 -B tools/xp2.py 0x.... Use the pinned Linux image. Do not use
   Capstone or a decompiler.
3. Preserve call boundaries where callees remain pending. Add a direct C++
   check for the behavior and rejection paths. Record evidence, omitted
   branches and uncertainty in docs/functions/.
4. Put the native RVA immediately above every reconstructed definition,
   including inline definitions and overloads, as
   // Linux XP2 RVA 0x.... Keep local helpers untagged. Remove the pending
   assembly and markers when complete; mark partial behavior and its missing
   branches in the record.
5. Run the focused check and audit commands in docs/stitching.md. Refresh
   current worklists after changing source markers or function records.

## Test evidence

Keep three kinds of evidence distinct. A live comparison calls the pinned
original engine and checks the same inputs against C++. An archived comparison
checks recorded output or state from that engine for a specific scenario.
Ordinary C++ unit checks exercise computed behavior, often with synthetic
inputs. Passing a C++ check alone does not establish parity with the original
engine; a capture only establishes the observed cases, not every branch or a
complete match. State exactly which fields, RNG draws and state changes were
compared.

## Build and verification

CMake builds the C++ static library, CLI and standalone check executables.
EASTL/EABase are pinned by cmake/EASTL.cmake; SQLite 3 is required for the
research catalog loader. Cargo.toml and tests/checks.rs only launch the C++
checks.

~~~sh
cmake -S . -B target/cpp -G Ninja -DCMAKE_BUILD_TYPE=Release -DC6_CHECKS=ON
cmake --build target/cpp -j 8
cargo nextest run --locked
python3 -B tools/stitch_audit.py
python3 -B tools/inline_assembly.py
~~~

The full ignored suite additionally needs the matching engine assets,
sysroot, fixture catalogs and research material, plus a clean committed
checkout. Use one original-engine runner at a time.

~~~sh
cargo nextest run --locked --run-ignored all --success-output immediate
~~~

The CLI smoke example and request formats are in README.md. For sampling,
expansion and NPC candidate analysis, see docs/sampling.md, docs/runtime_effects.md
and docs/npc.md; their counts describe the named historical inputs, not the
current worklist.
