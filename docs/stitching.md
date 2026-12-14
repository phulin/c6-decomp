# Implementing and auditing XP2 functions

The [address inventory](scaffold_inventory.tsv) gives a module for each
pending address in the initial active tree. Its baseline is the 61,281
method entries from commit `168eeac0` plus 2,092 namespace entries.
The module is the path without extension under `include`, `src` and
`tests`. Keep the row when promoting a function. Update the module
when moving pending code. Add a row when placing a new pending body.

## Find and implement a function

1. Select a simulation candidate using the [runtime worklist](runtime_worklist.md)
   and the [whole-image classification](classification.md). Find its
   declaration, pending definition and test marker by RVA, for example
   `rg 'XP2 .* 0x206d490' include src tests`. Read the GNU objdump listing in
   the body or run `python3 tools/xp2.py 0x206d490`.
2. Check DWARF ownership and the [split class decisions](scaffold_owners.tsv).
   Some simulator views share a native class. The table lists the native
   file and line, module for imported pending declarations where applicable
   and implementation modules. Multiple destructor entry points can share
   one declaration and definition. Inspect each listing.
3. Implement the behavior. Remove the listing and the three pending markers.
   Put `// Linux XP2 RVA 0x...` directly above the definition. Preserve
   the other addresses sharing a body. Replace the test marker with a
   direct test and register it. Record the implementation, test and limits
   in the [function records](functions/README.md).
4. Build and run focused tests. Then run both checks below. The first
   verifies the working tree and writes an index. The second verifies the
   listing text, including each address in shared definitions.

```sh
python3 tools/stitch_audit.py
python3 tools/inline_assembly.py
```

## Evidence

The [original import findings](scaffold_import.tsv) record historical paths.
The audit checks the corresponding decisions for [class owners](scaffold_owners.tsv),
[repeated tags](scaffold_tags.tsv), [shared bodies](scaffold_shared.tsv)
and [additional addresses](scaffold_outside.tsv). For repeated tags,
`primary_occurrence` counts matches in the primary file starting at one.
Reconstruct a mapped closure within its enclosing function. The audit checks
the enclosing signature against the native symbol and verifies its source path.

After generating the [graph](graph.md), run `python3 tools/classes.py` to
extract DWARF with LLVM 18, check GNU objdump instruction bytes against the
pinned image, index classes and methods and run isolated accessor checks.
Use `--render-only` to refresh the indexes using existing local inputs.
The raw types, enums and incomplete declarations are JSON Lines files in
`target/classes`. The class and method indexes use original DWARF lines.
`homes.tsv` records C++ sites and closure parents at the last successful audit.
A linked checkout can read the primary checkout's assembly and DWARF evidence.
