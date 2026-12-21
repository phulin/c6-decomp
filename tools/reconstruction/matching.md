# Comparing XP2 machine code

Use the [Clang 6 setup](clang6.md), generated headers, configured Debug
checkout and pinned Linux XP2 image. Run from the repository root.
The comparison uses whole translation units. Calibrating code generation
writes only to the matching Ninja build under `target/cpp/match` and
the reports under `target/reconstruction/match`. Native unit tests continue
to use the unoptimized build.

~~~sh
python3 -B tools/reconstruction/match.py --file native/src/GameCore/City/Commands/RangeAttack.cpp
python3 -B tools/reconstruction/match.py --all -j 8
python3 -B tools/reconstruction/match.py 0x2bbaa50 0x2bbab40
python3 -B tools/reconstruction/match.py --inlines 0x2422550
python3 -B tools/reconstruction/match.py --profile O1 --profile O2-no-inline 0x2c0bac0
python3 -B tools/reconstruction/match.py --source native/src/GameCore/Player/Units.cpp 0x2ba6270
python3 -B tools/reconstruction/match.py --calibrate -j 4
python3 -B -m unittest discover -s tools/reconstruction -p test_match.py
~~~

Use `--file` for every registered address in a source, or `--all` to
refresh the registered tree in `target/reconstruction/match/registered.json`.
These modes count missing symbols as failures and keep comparing other bodies.
They measure the strong symbols in `native/ports.tsv`. Other bodies, including
unregistered template instances, require separate verification. In a linked
worktree specify `--image` and `--tree` for the primary checkout's XP2 shared
object and generated declarations, and set `C6_CLANG6_ROOT` if needed.

To narrow the comparison, supply one or more hexadecimal RVAs. Registered addresses use the file and
mangled name in `native/ports.tsv`. To compare a new definition, pass a
complete candidate translation unit with `--source path.cpp` or an x86-64
relocatable object with `--object path.o`. Unregistered addresses require
a unique name shared by the object and XP2 at that address. Aliases for
identical spans can share a comparison. A missing or ambiguous symbol
stops the run. There is no link step.

Use `--inlines` to inspect the original inline frames with llvm-symbolizer-18.
The first reported location for each callee is an example from the original
DWARF. Debug information can omit frames. Use `--limit 0` for full GNU
objdump diffs, `--quiet` to suppress them, and `--json path` for detailed
per-address results. A normal comparison returns 0 when all selected cases
match, 1 for a difference or unresolved case, and 2 for a usage or build error.
A completed calibration returns 0 and writes `calibration.json` by default.

## Interpreting results

* `exact` means the full ELF function spans have equal size and bytes without fixups.
* `relocated` means equal bytes after resolving the object's PC-relative references at
  the XP2 address. PLT stubs and GOT slots must agree with the named symbol.
  Local mergeable constants and strings must match the referenced XP2 bytes.
* `unresolved` means the only outstanding differences are at unresolved
  relocation sites. These include local references and missing ABI variants.
  The matcher never silently equates constructor or destructor variants.
* `different` means the length or bytes differ beyond any unresolved sites.
  This includes differences in registers, instructions, internal padding,
  call targets and branch layout. Inspect the diff before changing behavior.

A matching function body says nothing about the implementations of its
callees, exception tables or the behavior of the entire program. A mismatch
alone is insufficient evidence of a gameplay bug.

## Calibration on the original 565 registered methods

At checkout `b8ecbe526`, the six calibration files contributed 429 methods
and the two validation files contributed 136. The file selection is in
[match_build.py](match_build.py). Each registered address in those files
contributes once, including short accessors. The sample will grow as new
definitions enter the manifest. Compare reports by RVA when revisiting it.
The library and DWARF identify Clang 6.0.0. The original optimization flags
remain uncertain. All profiles use C++17, libc++ 6, PIC and EASTL 3.05.02.

| Profile | Before fixes | After fixes |
| --- | ---: | ---: |
| O0 | 0 | 0 |
| O1 | 267 | 274 |
| O2 | 185 | 187 |
| O2-no-inline | 266 | 272 |
| O2-restricted | 267 | 274 |
| O3 | 182 | 184 |
| Os | 186 | 188 |
| Oz | 195 | 198 |
| Any tested profile | 322 | 331 |

O1 is the default. O2-restricted disables ordinary inlining, vectorization,
loop unrolling and strict aliasing. It matched the same 274 addresses as
O1 after the fixes. O2-neg5, which sets the LLVM inline threshold to -5,
matched 66 of the 136 validation addresses compared with 52 for O1.
Neither the source boundaries nor inline attributes are fully recovered.

An isolated control added `__attribute__((always_inline))` solely to the
definition of `FAutoVariable::get()` in copies of the sources. O1 then
matched 339 before the fixes and 348 after. That change is excluded from
the table. The original inline frames include `get()` at 0x1fe6b40,
`operator+=` at 0x2421000 and `operator->` at 0x2998ce5. All three sites
currently use `get()` in C++. This experiment cannot identify the original
source annotation.

### Selected discrepancies

* Visibility layer destruction at 0x2bbaa50 and moving at 0x2bbab40 must
  preserve the source grid width. Both now match. The initializer at
  0x2bbaa80 now uses the platform allocation call and clears the array
  after storing its address. Its branch layout still differs.
* Promotion lookup at 0x2ba6270 requires three tracked edits and now
  matches. Removal at 0x2ba62e0 requires four more. The remaining difference
  there and at 0x2b242b0 is EASTL's const-iterator erase signature.
* Build-charge updates at 0x2422550 must read and clamp the value before
  touching the archive. Both this method and the getter at 0x21d5f00
  match in the isolated inline control.
* Four Boost getters now call IsValid explicitly. The original and
  reconstructed checks both read the validity flag.
* At 0x2c0bac0 the operands of an equality comparison are swapped. At
  0x2bbab00 the loop increments a pointer with ADD versus LEA and then
  overwrites the flags. Neither difference changes the computed result.

## GameEffects compilation boundaries

Run `python3 -B tools/reconstruction/match_effects.py` to compare GameEffects
definitions that DWARF places in `_GameEffects_XP2_All.cpp`. The command
builds one incremental Clang 6 O1 object from the native GameEffects files
represented in that unit, ordered by first registered address. This approximates
the original compilation context. Definitions outside the GameEffects tree,
missing source and the original include order are outside this check.

Read `target/reconstruction/match/effects-unity.json` separately from the
individual-file report. The two reports overlap. Clang can see the definitions
of ArgumentProcessor constructors and the destructor when compiling the group.
This affects which entry point it calls and can also affect optimization.
The command exits 1 if any compared body still differs or is unresolved.
