# Working on the in-tree XP2 scaffold

Edit the actual C++ checkout. Missing declarations, definitions and tests live
in the owning module under `include/c6`, `src` and `tests`. A small number of
private classes live in a source file. All pending code is in disabled
`#if 0 // XP2 scaffold` blocks. These are editing locations. Neither a placeholder
nor a generated test counts toward behavioral coverage.

For example, inspect the pending research cost getter and locate the original
instructions from a checkout with access to the primary offline cache.

```sh
git grep -n 'XP2 .* 0x20a0e60' -- include/c6 src tests
python3 tools/xp2.py 0x20a0e60
```

The lookup prints the GNU objdump Intel listing as a block comment. The local
[reference headers](classes.md) contain the same assembly inside the native
class. Keep original instructions out of Git. The tracked declarations keep
addresses and logical placement. An index's line numbers describe its last
audit. The source tags are authoritative when lines move.

## Implement a function

1. Pick a simulation candidate. Search for `XP2 declaration .* stock` to
   find addresses selected by the stock graph. The full scaffold includes
   infrastructure, presentation and built-in AI that are outside our goal.
2. Read the nearby active C++, relevant RE notes, and the assembly. Consult
   [ownership flags](scaffold_mismatches.tsv) before enabling a split
   class. DWARF signatures can refer to native aliases or types represented
   differently in the simulator. A class may also have multiple destructor
   entry points or an existing equivalent helper.
3. Move the declaration and implementation into active code in that module.
   Use the simulator's logical types. Remove the three pending markers for
   the address. Put `// Linux XP2 RVA 0x...` immediately above the active
   definition. Preserve other pending methods and their guards. When an
   inline definition replaces the source placeholder, remove the placeholder.
4. Replace the test sketch with a direct test, register it and update the
   [function records](functions/README.md). New modules with only placeholders
   stay out of CMake until their first implementation. Register new sources
   and checks in CMake and the focused launcher in `tests/checks.rs`.
5. Run the focused checks and `python3 tools/stitch_audit.py`. The audit
   compares the original scaffold inventory and current records to live
   markers, including nested directories. It writes
   `target/classes/homes.tsv` in this checkout. Each pending address must
   have exactly one declaration, source and test in the same module.
   Existing shared implementations can have several documented sites.

## Placement evidence

The initial import selected a unique C++ class when the native addresses
agreed on an owner. It also used explicit homes for shared game objects and
a majority of at least three method anchors for split objects. Other classes
went into the module with the most address evidence, or a new module based
on the original source and type family. Large template families are grouped
into lexical ranges. The [review list](scaffold_mismatches.tsv) preserves
ambiguous or split placement, repeated source tags, shared native bodies
and signatures needing manual work. Rows marked `outside-scaffold` cover the
334 stock candidates without a generated class method, including free
functions, template instantiations and lambda cases. No separate scaffold
is generated for lambda bodies.

`tools/stitch.py` was the one-time staging importer. Do not regenerate
over the working C++. The [offline generator](classes.md) can refresh the
local evidence independently. A linked worktree without its own cache can
read the primary checkout's generated files through the lookup and audit.
