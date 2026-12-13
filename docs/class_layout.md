# Reading the local class layout

Run `python3 tools/classes.py` to generate the XP2 class references and review tree.
With current references, scaffolds and indexes in place, `python3 tools/class_layout.py`
refreshes just the tree from the working checkout. Run `python3 tools/class_layout_test.py`
for a synthetic check without the game files.

The generator replaces `target/classes/layout/` on success. Keep edits in the project
sources. The review tree is local, contains original assembly and stays outside Git
and the production build.

## Follow a method

Start in `target/classes/layout/docs/functions/random.tsv`. Search for
`0x2d48c40` to find the boolean constructor, or look up a class in
`target/classes/layout/classes.tsv`. Paths and one-based line numbers in the
module index are relative to the review tree except for `project_record`, which
points into the checkout. The class catalog's `reference` is relative to
`target/classes/`.

- `include/c6/random.hpp` starts with a copy of the project header. Disabled
  sections append the generated classes with assembly inside the classes.
  Each matched comment links to all corresponding RVA tags in the copied C++.
- `src/random.cpp` includes the reconstructed bodies. The tag above each body
  links back to its assembly. Inline definitions work the same way.
- `tests/random.cpp` contains the current C++ tests. The index preserves the
  function records' test references, status and limits. Other test languages
  remain in the checkout. These are documented claims, not new test results.
- `src/random.cpp.in` and `tests/random.cpp.in` hold review sketches. A single
  pair covers each eligible missing RVA. Existing tags or records, including
  partial records, suppress duplicate work. A skipped scaffold retains its
  index entry. Declarations without separate ELF bodies have no RVA or sketch.

## Placement and gaps

An exact address in a Linux XP2 RVA comment connects a native method to a
project module. This identifies a source annotation and does not verify the
semantics of the surrounding code. One class can span several modules.
The module with the most distinct matching addresses hosts the complete
reference, breaking ties alphabetically. Each other module indexes its own
matches there. Overloads, address aliases and multiple records stay visible.
Count distinct addresses for coverage. A partial record takes precedence
when records disagree.

Classes without matching tags go under `unmapped/`, grouped by the original
header basename. Unbound records keep their standalone reference comments
and a blank owner. `gaps.tsv` reports missing source tags and missing records.
Neither a similar name nor a test filename establishes an address match.
`summary.json` reports totals, including classes without mapped modules,
unbound records and declarations without matched bodies.
