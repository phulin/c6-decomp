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
python3 -B tools/reconstruction/match.py --all --catalog -j 8
python3 -B tools/reconstruction/match.py 0x2bbaa50 0x2bbab40
python3 -B tools/reconstruction/match.py --inlines 0x2422550
python3 -B tools/reconstruction/match.py --profile O1 --profile O2-no-inline 0x2c0bac0
python3 -B tools/reconstruction/match.py --source native/src/GameCore/Player/Units.cpp 0x2ba6270
python3 -B tools/reconstruction/match.py --calibrate -j 4
python3 -B -m unittest discover -s tools/reconstruction -p test_match.py
~~~

The default comparison profile is `O1-dwarf`, Clang 6 with
`-O1 -fno-strict-aliasing -g`. XP2 contains DWARF debug information. Clang 6
can schedule instructions differently when it has debug locations. For
example, the history dispatchers at `0x29e5230` and `0x29e7060` match with
debug information. This setting affects the comparison objects and compiler
pass diagnostics only. Native tests keep their unoptimized Debug settings.

Use `--profile O1-noalias` for the previous comparison without debug information.
Use `--profile O1` to reproduce the earlier plain `-O1` comparisons.
The source-based catalog at fbce13503 matched 59,150 of 80,794 addresses with plain
`-O1` and 60,025 with strict aliasing disabled, with no losses. Of the 875
new matches, 869 came from registry code. At 0x243de00, for example, XP2
increments the stored vector end pointer after writing the new element.
Plain `-O1` reuses the register holding the previous pointer instead.
This comparison is evidence for the compiler setting. It cannot establish
the exact original build flags. Each profile scores the whole catalog
independently.

For a controlled comparison run `--profile O1-noalias --profile O1-dwarf`
on the same files and headers. Keep their results separate. Use a copy
baseline from the same profile with `--check-copies`. To inspect a specific
build, pass the same `--profile` to `compiler_passes.py`.

The standard comparison puts each function in a separate text section.
When the only remaining differences are unresolved relocations and at least
one refers to a local text section, the matcher also compiles that file
without `-ffunction-sections`. This lets Clang emit short jumps between
nearby helpers, as in the civic and technology graph sorts. The second
object has its own incremental cache. The general fallback requires every
function in its shared `.text` section to match by unique symbol, binding,
size, bytes, verified relocations and position relative to a single XP2
base address. For a short tail jump the matcher can instead prove the
caller and each local destination individually. It checks the complete
unsplit caller, the positions and bodies of the local callees and every
split relocation. A branch over the jump to a return block must account
for the three-byte change in jump length. The JSON field `common_text_symbols` records how many symbols
passed that check. Object-only comparisons and calibration skip this step.

Use `--file` for every registered address in a source, or `--all` to
refresh the registered tree in `target/reconstruction/match/registered.json`.
For a batch of edits in one file, list the new addresses after the filename.
For example, `--file native/src/GameCore/Player/Units.cpp 0x2ba6270 --brief`
checks both the listed address and all existing registrations in one run.
Repeated addresses are checked once. An address registered to another file
is an error. Repeat `--file` to check several files together, placing each
list of new addresses immediately after the corresponding path. For example,
the following checks both files with a single incremental build.

~~~sh
python3 -B tools/reconstruction/match.py --brief \
  --file native/src/GameEffects/Objects/City.cpp 0x23e8d70 0x23e8ee0 \
  --file native/src/GameEffects/Objects/Unit.cpp 0x23f0b90 0x23f0d00
~~~

Add `--brief --diff-report target/cpp/mismatches.diff --limit 0` to see
the remaining names in the terminal and save their full instruction diffs
together, grouped by file. Read the report between edits without starting
the matcher again. A completed comparison replaces the report, leaving it
empty when every method matches. A failed compile produces no new report.
If you also use `--json`, each differing body includes a `diff` field.

For a focused check against an earlier full catalog, add
`--check-copies target/reconstruction/match/registered.json` to `--file`.
This checks each global or weak function emitted by the selected files
that matched in the baseline outside the registered set. For example,
a new stream reader can instantiate a fixed-point copy constructor that
already matched in another file. The new copy must match independently.
See the `copies` split in the JSON report. The full catalog still checks
for missing definitions, local functions and changes in other files.

For integration, add `--diff-report target/cpp/registered.diff --limit 0`
to `--all --catalog`. This saves all registered mismatches from the same
build that measures catalog coverage. Search for a source path or RVA to
review a group before the next compile. The separate catalog results
for unregistered symbols remain in JSON.

These modes count missing symbols as failures and keep comparing other bodies.
They measure registered symbols in `native/ports.tsv`. For recovered inline
methods the row still names the owning .cpp. The definition and its RVA live
in the sibling .inl. Regenerate the headers after editing those definitions
with `python3 -B tools/reconstruction/generate.py`. The generator places them
after their class declarations. An in-class default destructor instead
replaces its exact declaration at the recorded address, preserving the
class's choice of key function.
For `included` rows, the registered source is the translation unit that emits the
weak function. The address marker belongs in the directly included `.inl` file.
This keeps the implementation with its class even when a different caller
instantiates it. The source audit verifies the include and weak linkage.

Use `--all --catalog` to list every function defined in the pinned XP2
binary. The call graph and matcher read the same symbol table. Each address
appears once, with all its names in `symbols` and its byte count in
`original_size`. This includes the seven startup and cleanup routines whose
sizes the call graph infers. The per-profile JSON has these fields.

* `catalog.total` counts every address. `catalog.scope` breaks this down
  into `in`, `out`, `library` and any `unknown` decisions.
* Report progress as `catalog.matches / catalog.eligible`. Both numbers
  cover only addresses marked `in`. The library and out-of-scope rows
  stay in `catalog.results` with status `excluded`. An undecided row has
  status `unclassified`. Neither enters the mismatch list.
* Each row has a scope reason and a separate `implementation` field from
  the project notes and scaffold. That field can lag behind the C++.
  Use the comparison `status` to tell whether the compiler produced a
  matching body. A helper can match even when it has no source marker.

The scope rules in `match_scope.py` use the original names, documented game
functions, the runtime worklist, its exclusions and helper ownership.
`docs/runtime_lua_helpers.tsv` ties each local Lua helper to the callers in
its original source file. Only copies whose known callers are all excluded
inherit that exclusion. The tracked tables work without a local graph build.
Use `docs/functions/native/` for notes on work specific to `native/src`.

In-scope functions listed in `native/ports.tsv` retain their chosen source
and result in the profile's detailed comparison.
For other addresses the matcher checks global and weak function definitions
in all native translation units and the same template instantiations as
the native archive. The catalog also compares local lambda call operators,
constructors and destructors by enclosing function and full signature. Both
sides must have the same number of methods in the same order. Ordinals
normally shift by a single constant. In the catalog alone, local lambda
call operators can also be paired across numbering gaps when each body
has a distinct size and the ordered sizes agree. Clang assigned
`QueueNextTech` a number between two `DoTurnActivate` predicates in XP2.
Caller relocations still require independent verification.
If several methods share a signature, every pair must match in full,
including all relocations. An incomplete or inconsistent group is
ambiguous. The report records the original method as `peer` alongside
the emitted `linkage`. Source markers never select a candidate.

A verified callback can be the only caller of a template that takes
another lambda. The Great Works and missionary assignment callbacks
call two such knapsack specializations at `0x2057990` and `0x2176dd0`.
When a nested local jump needs a common text section, the catalog builds
that translation unit again without function sections and checks the
jump destination and callee body. Every copy of the callback must match
before its call can identify a new specialization. The matcher then
compares every emitted copy of that specialization independently.

A local helper with a unique mangled name in XP2 can also count when
a registered method references it through a verified relocation. The
matcher rechecks the helper body and all its relocations in every object
that emits it. A helper can match even when its caller differs.

A local template's name can change when its replacement must support
overlapping input and output. For example, recruitment at `0x2163db0`
uses an in-place merge. XP2's local `__set_difference` at `0x2165720`
has identical machine code. If no original matches by name, a direct
caller can use a unique local helper of the same size in the same original
compilation unit. The complete helper and all its relocations must match.
Its local calls must use the verified lambda operator of the enclosing
function, with the respective template's ordinal on each side. The original
call displacement cannot select between candidates.

For constructors, destructors and assignments of named local classes,
the symbol encodes the complete enclosing function signature. The matcher
can identify these members independently when both objects also define
that unique enclosing function. When a template takes multiple lambdas,
the same ordinal shift must apply to every lambda in every sibling.
Every sibling must match, including all relocations.

The comparison includes concrete GameEffects methods
in their factory units to reproduce the visibility of definitions in
`_GameEffects_XP2_All.cpp`. The definition repository also sees the collection builder definitions
from `_Definitions_XP2_All.cpp`, including the SQL getters that Clang
reduces to string literals. These units are for code generation only.
The `copies` table records each candidate source and
linkage. Every copy must match for an address to count. Different results
among copies are reported as `mixed` unless all are exact or relocated.
A missing body means no comparable symbol was emitted in this build.
An unmapped address lacks a source marker but can still match, for example
through an implicitly generated member. The catalog includes AI and legacy
source entries and does not establish simulator completeness.

Rows marked `inline`, `source-inline` or `defaulted` require weak emission.
The `source-inline` flag keeps the existing Debug source batch. For
`defaulted` constructors and destructors, the builder contains the RVA
at the value initialization site. The generator defaults the constructor at its first
declaration so Clang zero-initializes the object before construction.
XP2 returns a raw owning pointer and only releases storage on constructor
failure. If a later setter throws, the row can leak as in XP2.

Check original ELF binding and the compiled body before moving a method.
Other bodies, including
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

The disassembly labels source paths loaded from XP2 read-only data, including
filenames passed to placement allocation. Use `--inlines` to inspect the original
inline frames with llvm-symbolizer-18.
The first reported location for each callee is an example from the original
DWARF. Debug information can omit frames. Use `--limit 0` for full GNU
objdump diffs, `--quiet` to suppress them, and `--json path` for detailed
per-address results. For repeated file builds, `--brief` prints only the
remaining function names, RVAs, XP2 and candidate byte counts, and the
number of unresolved relocations. The JSON report still includes all results.
A normal comparison returns 0 when all selected cases
match, 1 for a difference or unresolved case, and 2 for a usage or build error.
A completed calibration returns 0 and writes `calibration.json` by default.

## Compilation context and local callbacks

Before registration, use `--source path.cpp 0xRVA --callbacks` with the
address of the enclosing function. This also compares each marked lambda
without changing the score or requiring a manifest entry.

Use `--file path.cpp --callbacks --brief` to inspect lambda call operators
at the source's XP2 address markers. Omit `--brief` for disassembly diffs.
The report compares every candidate with the same enclosing function and
argument types, ignoring only the compiler's lambda number. Multiple
operators can have identical bodies. These diagnostics do not resolve
ambiguous calls or change scores.

XP2 compiled GameEffects signal subscribers and the definition of
`Instance::GetSignals` together in `_GameEffects_XP2_All.cpp`. See the
DWARF units at 0x2329200 and 0x2375050. For individual GameEffects sources
calling `GameEffects.GetSignals()`, the comparison build also includes
`GameEffects/Instance.cpp`. This lets Clang see that the receiver is unused.
These comparison objects overlap and must remain separate from the linked
library build.

The same GameEffects compilation unit contains the dynamic modifier
factory (`0x2327e00`), the collection and effect parameter constructors
(`0x241b730`, `0x241b760`), and type metadata (`0x233ccc0`). Factory
comparison objects include these definitions when used. That lets Clang
derive which calls can throw and which can change the argument vector.

Requirement sources that construct an `ArgumentProcessor` also include
`GameEffects/ArgumentProcessor.cpp` for comparison. The constructor and
its callers share `_GameEffects_XP2_All.cpp` (see `0x2326200` and
`0x237f470`). Clang can then select the same constructor entry point as
XP2, even when the library exports separate PLT entries for both variants.

GameEffects object queries also share that unit with the interface ID
getters (see `0x23e9ac0` and `0x2459c00`). The comparison includes the
corresponding interface definitions so Clang can load GUID constants
directly. The native code keeps a single definition for each ID.

XP2 likewise compiled the history listener callbacks and their shared
lookups in `Game_History_MomentHandlers.cpp`. The comparison builds for
history files calling `Listen` include `IHistoricMomentDispatcher.cpp`
so Clang sees which operations use their receiver (see `0x29e1760` and
`0x29ea130`). The native archive still links each definition only once.

When several local objects share a symbol such as `ms_InstancePool`,
the matcher uses the caller's DWARF compilation unit to select the
corresponding ELF file symbol. Ambiguous references remain unresolved.
Successful filename lookups are cached under `target/reconstruction/match/units`
by verified image digest and caller address.

A local initialized scalar must match a unique named object in `.data`
with the same size and initializer bytes and no overlapping relocations.
For static destructor registration the matcher resolves `__dso_handle`
only when the unique local object in XP2 has a self-referential
`R_X86_64_RELATIVE` relocation.

A captureless lambda's `__invoke` can use a short jump in XP2 and a
relocatable near jump in the split object. To resolve a pointer to that
thunk, the matcher verifies both jump destinations and compares the
entire named call operator, including its relocations. The two jump
encodings themselves still differ.

Clang numbers lambdas across a translation unit. When the literal local
symbol is absent, the matcher can resolve a different ordinal with the
same enclosing name and signature. Local helper bodies must still match
uniquely. For libc++ 6 function objects the matcher follows the call
operator slot in both tables, checks the forwarding instructions and their
jump destinations, then compares the actual callback body. A short jump
in shared text and a long jump across sections can identify the same
callback. This does not give either forwarding thunk a matching score.
The JSON evidence records the original symbol and callback address.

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

### Matching boolean returns across files

Group callers with the same final comparison and inspect the jump targets
in XP2 first. At `0x2b2bc40`, the signed `jge` skips the instruction that
clears the return value. The starting era must be at least the obsolete
era. At `0x2aaeab0`, the missing-promise branch jumps directly to the
true return. Both were behavior differences.

When the conditions agree, look for `mov al, 1`, a conditional jump and
`xor eax, eax` in XP2 where Clang emitted `setcc`. Try nesting the
successful comparison inside the positive guard with a shared false
return. The seven gold and faith purchase checks in `1819015fa` matched
with this structure. For example, `Treasury::CanAffordBuilding` checks
the city before computing the cost, then returns true if the cost is
within the balance. Check the other callers in the same matcher run.
Retain the original call order and the lifetimes of temporary objects.

### Comparing short guard sequences

Check the arguments of each call before adjusting branch order. In
`RevealAllPlots` at `0x2bc5170`, both versions were 152 bytes. XP2 pushed
the component ID address, 1, -1 and 0. Reading those arguments in reverse
order gives `bAlwaysSeeHidden = false`, `iSourceCenter = -1` and
`iSightRange = 1`. The previous version forced hidden visibility and
passed a range of zero.

If the arguments and jump targets agree, use DWARF source lines to group
related guards. In `OnForeignUnitMovedNearCamp` at `0x2639ab0`, giving
`IsActive()` its own early return ahead of the pointer checks restored
XP2's test order. In `IsValidToStartQuest` at `0x2c95230`, the quest type,
invalid players and equal players each have their own early return.

For a short sequence of independent checks, compile several plausible
groupings in one scratch translation unit. Keep all calls and potentially
unsafe accesses in their original order. Give each candidate a separate
name in a local copy of the generated declaration. Leave the shared
headers unchanged. Compare the instruction sequences to select the
simplest candidate, then verify it under the original method name in the
real file. Only the regular matcher can confirm its relocations.

### Inspecting one registered function

Use the [register allocation](../../.agents/skills/clang6-regalloc/SKILL.md)
or [instruction selection](../../.agents/skills/clang6-isel/SKILL.md) skill
for the relevant pass sequence. The helper reuses the default comparison
context. It discards the assembly output and leaves Ninja objects alone.
Run it only when a matcher diff needs diagnosis.

~~~sh
python3 -B tools/reconstruction/compiler_passes.py 0x20c4c10 --stage greedy --stage physical
~~~

### Diagnosing register swaps

If the calls, comparisons and loop instructions agree but registers differ,
check the branch that enters the loop. At `0x20c4c10`, `0x20d3e20` and
`0x20d4020`, an early return for a missing player or nonzero discount gave
the count and the collection opposite registers from XP2. Keeping the null
data return and enclosing the loop in
`if (analysis.Player && analysis.DiscountRate == 0.0f)` matched all three.
See the source diff in `5ca353001`.

For the first method, Clang 6 emitted `fcmp une` for the early return and
`fcmp oeq` for the positive check. LLVM 6's
[branch heuristic](https://github.com/llvm/llvm-project/blob/llvmorg-6.0.0/llvm/lib/Analysis/BranchProbabilityInfo.cpp#L649-L684)
favored the true edge for both
[predicates](https://github.com/llvm/llvm-project/blob/llvmorg-6.0.0/llvm/lib/IR/Instructions.cpp#L3521-L3527).
The loop entry probability changed from 37.5% to 62.5%. This changed spill
weights and the eviction order for `r14` and `r15`.

To diagnose similar cases, use the matcher's Clang command with
`-mllvm -print-before-all -mllvm -filter-print-funcs=<mangled-name>`.
Compare the successor probabilities in the machine IR immediately before
greedy register allocation. Check short-circuit evaluation, NaN handling and
the order of side effects before accepting a rewritten condition.

## Verifying relocations for the 565-method sample

The historical experiment used the 1.11.03 headers and eight original source
files in the matcher worktree. The command below uses this checkout's
3.05.02 headers by default. Pass `--eastl-include DIR` to override them.

~~~sh
python3 -B tools/reconstruction/match.py --calibrate --profile O1 --profile O2-restricted \
  --inline-get --inline-assign --include FixedPointT.inl --include Types/Vector.inl \
  --json target/reconstruction/match/verified-vector.json
~~~

The two inline switches include the accessors before the source for code generation.
Both attributes are now present in the native definitions. The first targets
FAutoVariable::get() and the second targets its const-reference assignment
operator. Move assignment stays unchanged. Repeat `--include HEADER` to expose
template definitions in the given order. Ninja caches these configurations
separately. Each report records the switches, headers, profiles and hashes
of the reference binaries.

The matcher checks extra references automatically. Inspect `evidence` at
each relocation offset in the JSON results.

* XP2 and host aliases require two unique function symbols with the same
  section, address and nonzero size in one binary. Host evidence only
  applies to XP2 imports. The matcher looks for Civ6 beside the XP2 image
  or uses `--host PATH`, and verifies its digest before using it. Without
  the host executable, unresolved imports remain in the report.
* For source comparisons the matcher may compile additional registered
  definitions using the same profile. These never enter the sample count.
  A candidate alias requires the complete and base variants to share a
  single object span and the callee bytes to match XP2 after relocation.
  Nested constructor and destructor calls require the same proof at every
  step. A circular dependency alone proves nothing.
  The full `--catalog` build can also prove an unregistered weak template
  alias. At least one object must emit both variants at the same span.
  Every object defining the variant absent from XP2 must supply that
  proof. All emitted copies of the XP2 variant must match independently,
  including copies that lack the alias. File-only comparisons can leave
  these references unresolved because they omit the instantiation units.
  With `--source`, the matcher identifies unregistered callers by RVA and
  object symbol before following the same registered callees. The matcher
  skips these auxiliary builds for `--object`.
  Deleting destructors are excluded. The report lists unproven variant
  pairs under `unverified_variants` when the original call points to the
  other variant.
* A switch table must occupy a dedicated read-only section named for the
  function. Every four-byte entry must be a PC-relative relocation into the
  same function. The matcher relocates the entire table and checks every
  byte at the address referenced by XP2 before accepting the reference.
* Inlining can leave file-local helpers without direct calls. For repeated
  internal names such as `Lua::Details::Push`, the matcher can identify a
  rebuilt file by at least two independently matched strong functions.
  All such anchors must belong to one XP2 DWARF compilation unit. That
  unit must agree with both the ELF file record and DWARF for the helper.
  Every emitted copy of the overload must pair with a different original
  and pass the normal byte and relocation checks. Unpaired originals stay
  missing. The catalog records the supporting RVAs in `unit_anchors`.
* Local PC-relative calls require one candidate symbol and exactly one
  matching XP2 helper body with the same name. When all same-named local
  helpers have ELF file records, the caller's DWARF compilation unit limits
  the search to that file if known. This excludes lambda numbering, which
  is handled separately. The matcher follows nested
  references up to eight levels. For repeated constant names the caller's DWARF compilation unit
  must identify a single ELF file-local object. Named constants require a unique target,
  identical size and bytes, and a whole read-only section without fixups
  in the candidate. Local vtable references require the same symbol name, binding,
  size and an in-range address point. This checks the referenced address,
  without comparing every slot in the table.

The table uses the same 565 RVAs with getter inlining enabled throughout.
Each row adds one change to the preceding row.

| Configuration | O1 matches | O2-restricted matches | O1 unresolved | O1 different |
| --- | ---: | ---: | ---: | ---: |
| Previous matcher | 396 | 396 | 92 | 77 |
| Verified aliases and local references | 450 | 450 | 38 | 77 |
| Inline const-reference assignment | 461 | 455 | 27 | 77 |
| Include FixedPointT.inl | 483 | 477 | 5 | 77 |
| Include Types/Vector.inl | 486 | 480 | 3 | 76 |

The 54 gains from relocation verification comprise 15 methods with host
aliases, 36 with verified candidate aliases and three with local helpers.
The vector include gained four O1 matches and lost one at 0x1fccc80 due
to stack setup placement. The three unresolved methods in the last row
are 0x2bbb130, 0x2c054f0 and 0x28ceb00. Including FAutoVariable.inl globally
also requires stream operators absent from the visibility translation unit.

## Earlier calibration on the original 565 registered methods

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

O1 was the baseline for this calibration. O2-restricted disables ordinary inlining, vectorization,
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

## Comparing EASTL headers with getter inlining fixed

Use a separate report
path per version. The following example uses the 3.05.02 pin.

~~~sh
inc=target/reconstruction/EASTL-3.05.02/include
out=target/reconstruction/match/eastl/3.05.02
python3 -B tools/reconstruction/match.py --calibrate --inline-get \
  --profile O1 --profile O2 --profile O2-restricted \
  --eastl-include "$inc" --json "$out/after.json"
~~~

The compiler uses a virtual copy of FAutoVariableAccess.inl with an
always_inline attribute on get(). It includes this copy before the source so
the attribute is visible at template instantiation time. That raised the
earlier 348 matches to 368 on the same 565 addresses. The native header now also has this attribute. The measurements below include ten further matches
from the district and influence corrections.

| EASTL headers | O1 | O2 | O2-restricted |
| --- | ---: | ---: | ---: |
| 3.00.00, 3.01.00, 3.01.01, 3.02.01, 3.04.00, 3.05.00, 3.05.02 | 378 | 187 | 378 |
| [1.11.03 community snapshot](https://github.com/paulhodge/EASTL/tree/6fb0f1a0f743ebd674f227ff91b7cee46b0ea7ac) | 379 | 187 | 379 |
| Temporary 3.05.02 copy with mutable vector erase parameters | 380 | unmeasured | 380 |

All eight unpatched header sets reproduced 4,794 generated class sizes,
13,895 field offsets and 3,450 base offsets. Another 25 classes were
outside the generated set. All seven 3.x versions gave the same status
at every address per profile. Under O1, 96 bodies had at least one
relocation referencing an EASTL symbol. Inlined operations can leave no
such reference.

For the early releases without EASTL/string_view.h this experiment used
a copy of the declaration tree with a forward declaration for the two
string-view aliases. For 1.11.03 it also included complete container
element types. Those changes were specific to the experiment.

The pinned headers use mutable iterators for list erase and splice.
XP2 exports single and range erase at 0x2917cb0 and 0x28e40e0, and
splice at 0x29b5750 and 0x29b5790. With const iterators, Clang adds a
conversion and calls a different overload in diplomacy sessions.

XP2 also allows exceptions from mutable list `begin()` and `end()`.
The exception table for the session destructor at 0x2916d70 covers all
six calls to those methods. The virtual deletes and iterator increments
fall outside the cleanup ranges.

The two const Emergency Manager queries at 0x292ecf0 and 0x292edf0
have separate cleanup targets for list `begin()` and `end()`. Clang 6
also needs the list iterator constructor taking a node pointer to allow
exceptions. With only the accessors changed, both methods are still
four bytes short. With all three declarations and definitions changed,
both methods match and the session destructor also matches.

Both vector erase calls at 0x2ba62e0 and 0x2b242b0 match with mutable
iterator parameters. The 1.11.03 snapshot also emits extra exception
cleanup in the PlayerChoices constructor at 0x2994540. The last row
isolates the signatures by changing only the declarations and definitions
of the two forward-iterator erase overloads in a copy of vector.h.
These historical checks were made in the matcher checkout. They do not identify the exact XP2 library version.

The district loops now reload the end iterator and the six GetNext and
EditNext overloads retain their result across a loop break. All nine
district methods match. Influence::GetVirtualTokensReceived at 0x2b21490
now wraps the final addition at 32 bits and matches. The two copy-strategics
counters use 32-bit updates and destroy the temporary null parent pointer
before looking up the player. Their exception cleanup and constructor
and destructor references still differ.
