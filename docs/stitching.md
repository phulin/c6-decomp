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
   rejected operations where applicable. Put
   // Linux XP2 RVA 0x... immediately above every reconstructed definition,
   including inline definitions and overloads. Do not invent addresses for
   local helpers.
4. Remove the pending listing and markers when the function is complete. For
   partial work, retain pending status and document the missing branches and
   limits in its function record. Keep original-engine comparisons,
   archived captures and computed C++ checks clearly distinguished.

The focused [function records](functions/README.md) connect addresses,
implementations, checks and limitations. For shared generic code, consult the
matching guide under docs/templates; its marker and assembly checks cover the
named instantiations, not every gameplay caller or binary layout.

## Audit and checks

Configure CMake with C6_CHECKS enabled, build the focused check target, then
run its corresponding nextest filter. For example:

~~~sh
cmake -S . -B target/cpp -G Ninja -DCMAKE_BUILD_TYPE=Release -DC6_CHECKS=ON
cmake --build target/cpp -j 8 --target check_combat
cargo nextest run --locked combat
~~~

Run the address and assembly/template audits after updating markers or
records:

~~~sh
python3 -B tools/stitch_audit.py
python3 -B tools/inline_assembly.py
~~~

The stitch audit checks source locations, markers, provenance and import
decisions. The [import findings](scaffold_import.tsv) preserve the original
paths at commit `b204c9524`. Look up the address in
[implementation sites](scaffold_tags.tsv) for current paths.
The inline assembly audit checks retained listings and template
coverage against the pinned image and local indexes. Their inputs include
DWARF, GNU objdump and graph caches; see the relevant guide under
docs/templates for family-specific commands and limits. After regenerating
the [graph](graph.md), python3 -B tools/classes.py refreshes the DWARF and
method indexes against the pinned image. Its --render-only option reuses
existing local inputs.
