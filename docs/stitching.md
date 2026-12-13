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
   [resolved owners](scaffold_owners.tsv) before enabling a split
   class. DWARF signatures can refer to native aliases or types represented
   differently in the simulator. A class may also have multiple destructor
   entry points or an existing equivalent helper.
3. Move the declaration and implementation into active code in that module.
   Use the simulator's logical types. Remove the assembly comment and all
   three pending markers for the address. Put `// Linux XP2 RVA 0x...` immediately above the active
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

The [original import findings](scaffold_import.tsv) are fixed audit inputs.
Each entry has a decision in one of four tables. Keep the decisions current
when moving code. The import records describe the initial tree.

* [Class owners](scaffold_owners.tsv) give the native header and line,
  simulator module, declaration target and other implementation sites.
  Follow DWARF for ownership and inheritance. A native target retains its
  own type when the simulator uses several views of that type or combines
  distinct classes. A `c6::` target names an existing class. Some classes
  have no pending methods left.
* [Repeated addresses](scaffold_tags.tsv) identify the primary implementation
  and any additional sites for the same native body. When the same file
  has multiple tags for an address, `primary_occurrence` counts matching
  tags from one in file order. Count the RVA once.
* [Shared bodies and signatures](scaffold_shared.tsv) give the declaration
  home for the two internal-linkage route tables and the city operation
  handler. Each shared address has one source and one test.
* [Additional stock addresses](scaffold_outside.tsv) link compiler-generated
  closures to their enclosing functions. Reconstruct each closure with its
  parent. The audit checks each parent signature against the demangled
  symbol and indexes its location with status `folded`. Entries marked
  `scaffold` have their own declaration, definition and test markers.
  Library-owned bodies stay out of the scaffold. Use standard C++ or
  upstream EASTL where appropriate. Keep game-owned methods that accept
  or return library types, and test any observable ordering or RNG effects.

`tools/stitch.py` was the one-time staging importer. Do not regenerate
over the working C++. The [offline generator](classes.md) can refresh the
local evidence independently. A linked worktree without its own cache can
read the primary checkout's generated files through the lookup and audit.
