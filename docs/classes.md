# XP2 reference headers and scaffolds

[Browse the review tree](class_layout.md) to follow existing simulator functions
to their native declarations, assembly and tests. For example, open the
[Random header](../target/classes/layout/include/c6/random.hpp) and search for
`0x2d48e60`. The original instructions appear in a block comment inside the
class. Only the independently written simulator runs.

## Reproduce

Use the pinned Linux XP2 image, Python 3.11+, GNU binutils, a C++20 compiler
and LLVM 18 development tools. Build the [graph tables](graph.md) first.
Run from the repository root.

```sh
python3 tools/classes.py
python3 tools/classes_test.py
```

The default command extracts types, checks disassembly against the image,
refreshes the [scalar candidates](accessors.md), renders the references,
compiles and runs the isolated scalar tests, then creates the review tree.
Use `--render-only` to reuse the generated type, assembly and scalar indexes
after changing the implementation records. Use `--reference-only` to omit
the layout step. Regenerate from scratch after changing the extractor,
compiler tools or graph. Keep edits outside `target/classes/`, which contains
disposable local data. The separate `tools/class_types_test.py` fixture
requires clang++-18. The layout fixture is `tools/class_layout_test.py`.

## Find a declaration

```sh
cd target/classes
awk -F '\t' '$1=="GameCore::Unit::Instance"' classes.tsv
awk -F '\t' '$1=="0x2d48e60"' methods.tsv
awk -F '\t' '$2=="GameCore::Map::Territory::OceanSplitter"' methods.tsv
```

* `types.jsonl` contains merged definitions from the GameCore, GameEffects
  and Hex namespaces. Each record includes the C++ name, source location,
  size, bases, member declarations, offsets where known, signatures and
  evidence for standalone bodies. Nested types have their own records.
  `incomplete.jsonl` keeps types without a known layout separate.
  `enums.jsonl` and `enums.hpp` contain namespace enums.
* `reference/` holds the readable headers. `methods.tsv` lists one row
  per declaration and matching ELF address, preserving overloads and ABI
  variants. A blank RVA means there was no separate match. Free functions,
  local closures and other indexed routines without a matching class method
  have separate evidence in `unbound.tsv`.
* `assembly.json` maps exact addresses to byte ranges in `assembly.txt`.
  GNU objdump uses Intel syntax. The generator checks every decoded byte
  against the pinned ELF and checks every symbol extent for gaps. Local
  jumps retain their PCs. Imported names and nearby symbol labels are
  disassembler hints. Consult the graph for relocation and dispatch evidence.
* `scaffolds/` contains editable starting points to copy out for manual work.
  Source templates list calls and possible indirect targets. Review signature
  gaps and translate native types to the project's logical model. Lambda
  bodies and lambda-dependent signatures retain evidence only. Each missing
  test explicitly fails until supplied with a fixture and expectations.
* `scalar_checks.cpp` exercises generated scalar methods on isolated fields.
  It checks field reads, writes and sibling preservation. Live field mappings
  and native behavior still require verification before adding records.

The references include classes outside gameplay scope. Counts in
`summary.json` describe extraction coverage. Use the graph's scope and
current implementation records to choose simulation work. Multiple native
addresses can describe a single declaration. Conversely, a declaration may
only have inline code. The generator never invents a separate body for it.

These headers are for source review. Missing type dependencies, artificial
names, template instantiations, optimized-away parameters and incomplete
debug records can prevent standalone compilation. Virtual bases can require
runtime offset expressions. The generated layout keeps these declarations
disabled. Running native instructions would also require the original ABI,
object layouts, imports and live process state.
