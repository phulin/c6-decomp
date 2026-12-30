# XP2 builds and comparisons

Run the commands below from the checkout root. The driver uses
`target/xp2` for generated sources, objects, links, comparisons and local
snapshots. Paths passed to the tools are relative to that directory.
The native Debug tests keep their own build in `target/cpp`.

## Setup

Use the CMake, Clang 6 and EASTL setup from the
[build guide](../reconstruction/README.md). The shared declarations live
under `src`. Regenerating the old namespace-based tree is unnecessary.
Use Python 3.12, Ninja, GNU binutils and LLVM 18. For Windows install Wine
and keep the VS2015 x64 compiler and SDKs under `../vs2015-toolchain`.
The [compiler launcher](cl) uses `vc`, `kits/8.1`, `kits/10` and the
local `wine` prefix there. The driver creates the two XP2-specific
`basic_ios` declarations from the installed VS2015 header.

Linux reads `../c6-assets-linux/libGameCore_XP2.so` and its `Civ6` host.
Windows targets `../c6-assets/DLC/Expansion2/Binaries/Win64/GameCore_XP2_FinalRelease.dll`
and uses the game libraries in `../c6-assets/Base/Binaries/Win64Steam`.
The 2020 DLL and map in `../c6-assets-linux/DLC/expansion2/binaries/win64`
provide evidence for names in the 2024 DLL. Keep game files and generated
reports outside Git.

## Working on one file

Look up the source path in [the Linux units](../../data/xp2/linux-units.json)
and [the Windows units](../../data/xp2/units.json). The keys identify the
object that includes the file. The following example compiles one unit on
each platform. Use `focus` as a separate Windows output directory so the
last full comparison stays intact.

~~~sh
python3 -B tools/xp2/xp2.py build_linux --unit Player_Influence
python3 -B tools/xp2/xp2.py linmatch Civ6/Src/GameCore/XP2/Common/Player_Influence.cpp
python3 -B tools/xp2/xp2.py pch
python3 -B tools/xp2/xp2.py ub focus '^Player_Influence$'
python3 -B tools/xp2/xp2.py winfocus focus/Player_Influence.cpp.obj
~~~

`linmatch` reports definitions emitted by the selected source. `winfocus`
uses the last full Windows coverage report and checks the selected objects.
Run the full commands once to initialize that report. The `pch` command
reuses the precompiled header until its inputs change.

Before every source edit, inspect the current Windows and Linux objects against
their targets; do not build just to establish a pre-edit baseline. Record the
source file, target address and expected symbol, compiled symbol, and byte or
instruction difference on both platforms. Treat missing, ambiguous, or failed
lookups as unresolved evidence. A symbol absent from one platform is
version-only only after checking the full original object and the corresponding
implementation or inline caller there. Run both comparisons again after an edit
before accepting it.
Use the newest compiled-object manifest for each affected unit (for example,
the current `focus` output), not a historical snapshot when the source or PCH
has moved since it was built. Require an explicit result on both platforms;
empty filtered output, stale objects and absent or ambiguous lookups are not
passes.

Solve both targets backwards for one shared C++ source. Before editing, write
down what Clang 6 needs to emit the Linux target and what MSVC needs to emit the
Windows target, then choose a source form in their intersection and predict
both results. Explain why any existing match should remain stable. For
example, in climate notification bounds, spelling the signed check as
`iCurrentLocation <= -1` instead of `< 0` gives MSVC the DLL predicate while
Clang 6 canonicalizes both forms to the same Linux code. If both platforms
miss, use their two target differences to predict one shared change.

The [paired matching playbook](../../.agents/skills/msvc2015-match/PLAYBOOK.md)
groups worked examples by the first difference in the assembly.

For compiler-specific investigation, see the [VS2015 matching](../../.agents/skills/msvc2015-match/SKILL.md), [Clang 6 instruction-selection](../../.agents/skills/clang6-isel/SKILL.md), and [Clang 6 register-allocation](../../.agents/skills/clang6-regalloc/SKILL.md) notes.

To capture Clang stages for a source trial, run from `target/xp2` and use
`lin.B` from `lin.py` for the XP2 wrapper, `compiler.h`, include paths and
defines. Filter diagnostics to the target’s mangled symbol and keep the
scheduler, greedy allocator and stack-slot-coloring dumps. Generic
reconstruction flags miss XP2 compile context. If the matcher uses an extra
generated-tree include path, pass that same tree to the capture.

~~~sh
python3 -B - <<'PY'
import subprocess, sys
sys.path.insert(0, '.')  # run this from target/xp2
import lin
source = 'src/Civ6/Src/GameCore/XP2/Common/Player_Influence.cpp'
mangled = '<target-mangled-symbol>'
command = [*lin.B, '-O1', '-fno-strict-aliasing', '-g',
           '-mllvm', '-filter-print-funcs=' + mangled,
           '-mllvm', '-print-before-all', '-S', source, '-o', '/dev/null']
subprocess.run(command, stderr=sys.stdout, check=True)
PY
~~~

When the Clang mismatch is limited to register placement, trace the target
values through scheduler, greedy allocation and physical-register output.
Identify the decisive live-range interference, copy hint/coalescing, or spill
weight before proposing one source change; compare the stages to determine
whether divergence starts before allocation. A Linux exact match constrains the
shared source. Do not infer MSVC decisions from LLVM internals. Recheck both
platforms after the edit.

To save a comparison between full builds, pass every object changed since
the last full report to `winfocus` together with `--snapshot matches/progress.gz`.
It keeps the full report for other objects and refuses to save if a previously
matched address is missing from the selected objects. Use the resulting file
with `compare --windows`. Each snapshot starts from the last full report.

MSVC can change lambda names when the source path changes. For a single
recompiled file, `winfocus` pairs generated names when the lambda definitions
match uniquely. The enclosing function can change if it still references the
same symbols in order with the same addends. When a callback body changes,
the focused comparison also locates its table using the full comparison's
rules. It checks for competing call sequences in the other objects using the
cached definitions. The DLL data and instruction checks still apply.
After moving the checkout or reorganizing sources, refresh the callback
information from the new full build before comparing files.

~~~sh
python3 -B tools/xp2/xp2.py winevidence --build
python3 -B tools/xp2/xp2.py wininterpolate --build
python3 -B tools/xp2/xp2.py winnames --build
python3 -B tools/xp2/xp2.py wincoverage --prepare-focus
~~~

For a lambda stored in `std::function`, the type getter can match even when
MSVC assigns the rebuilt lambda a different name. To recover the original
symbol, the comparison pairs 2020 and 2024 callback tables using the copy,
move and call methods. It looks up the 2020 type name in the 2024 DLL before
reading the getter. Some consecutive tables have their type names in
reverse order. Between two known tables the comparison can predict further
names if every intervening table and descriptor is present and unclaimed.

MSVC also sorts adjacent lambda type getters by their generated names.
The comparison partitions the descriptors between fully identified groups.
It uses a partition only if every slot is needed or the independently
identified callback tables leave exactly enough slots for those descriptors.
A conflict with a 2020 prediction requires at least two agreeing names on
each side within the same group. This prediction uses no getter instructions.

Each name must be unique and the five other methods must match, including
their references. The comparison then applies the
compiled relocation and checks every byte of the getter. This counts the
function only. The rebuilt type name in the data section can still differ.

The full report writes these name pairs to `closure-types.csv`. With
`winfocus --save result.csv`, they are in `result-types.csv`.

## Function tables

[HavokScript](../../data/xp2/havokscript.tsv) is outside the decompilation
scope. The SDK still supplies code required by the game. The tables omit
86 Linux and 167 Windows addresses, including Windows jumps to imported
SDK calls. Nine Windows addresses also implement game methods. Those
remain in the Windows table under their game symbols. A function that
takes a Lua state, such as `GameCore::luaL_optbool`, stays in scope when
it belongs to the game. Compare snapshots taken with the same scope.

[Windows](../../data/xp2/windows-ports.tsv) covers all 37,778 in-scope
entries of the 2024 DLL. Look up a function by its address in the DLL
(`rva`). This remains unique even when several generated functions share
a compiler symbol. Every entry has a display name and `name_evidence`.
When a compiled function matches at an estimated address, the display
name follows the matching compiler symbol. The label `matched symbol`
identifies one matching implementation. Other functions can share that
address. Reviewed names and original DLL lambda IDs are kept separately
from this rule.

The `linkage` column holds the best available compiler symbol. The
`object` and `output` columns identify the object and source file where
known. Blank fields mean that the corresponding information is missing.
The `evidence` column describes how the source was assigned.

| Evidence | Meaning |
| --- | --- |
| native, inline, included | A specific source and symbol tracked across builds |
| review, unit | A source from the project notes or the only file in the object |
| identifier, caller | Likely source inferred from a C++ identifier or a caller |
| nearby, object estimate | Estimate from neighboring addresses or the main file of a combined object |
| object, name | Only an object or name could be assigned |
| runtime, import | Runtime library function or linker-generated import jump |

The Windows match count uses the entire table. Comparisons with older
snapshots also track the original source subset. Naming a function or
estimating its source does not count it as a match.

[Linux](../../data/ports.tsv) tracks 42,041 of the original 42,127 address and symbol pairs. When several
files compile together, the source identifies their shared object. For an
inline definition, prefer its existing object if it still emits the symbol.
Otherwise use the strong definition or the first weak copy in link order.
Within a group, follow calls from known sources to identify a consumer
where possible. The source can represent the group when callers are
ambiguous. The optimized check uses the original Linux comparison rules,
including a second compilation of affected units for short jumps.

Run these commands after building the objects and preparing the Windows
report. Add `--write` to install the changes after reviewing them. Use
`--focus focus/Player_Influence.cpp.obj` with `ports windows` for a
replacement object. If you saved a CSV with `winfocus --save`, supply
that path with `--focus-report` to include new matches and corrections to
the source of previously matched addresses. When the linker combines
identical destructors, the report prefers the class named in the DLL
inventory.
Regenerating the files does not compile the project.

~~~sh
python3 -B tools/xp2/xp2.py ports linux
python3 -B tools/xp2/xp2.py ports windows
python3 -B tools/xp2/xp2.py registered --save matches/linux-rows.gz
~~~

`track` reports Linux registrations alongside whole-library results.
`wincoverage` and `winfocus --snapshot` record Windows registrations.
`compare --fail-on-regression` checks both address sets independently.
New Windows source registrations can be added within the current DLL
inventory. Removing a registration, changing its symbol, or changing the
set of in-scope DLL addresses requires a new baseline.

## Full comparisons

On a fresh checkout, build the address correspondence, compile both
platforms, derive Windows names and record the baseline.

~~~sh
python3 -B tools/xp2/xp2.py align
python3 -B tools/xp2/xp2.py track --save baseline -j 8
python3 -B tools/xp2/xp2.py names
python3 -B tools/xp2/xp2.py wincoverage --prepare-focus --save matches/windows-baseline.gz
~~~

`track` builds the archives, checks the links and measures Linux matches.
For Windows it also writes diagnostic counts based on the old map.
Use **wincoverage** for the in-scope Windows match count. It checks the
compiled instructions and the addresses referenced by those instructions.
The [exclusion list](../../data/xp2/windows-exclusions.tsv) identifies
unresolved symbols from World Builder, major civilization AI and omitted UI.
An archive with those unresolved symbols cannot link as a standalone DLL.

For a later checkpoint, choose unused snapshot names. The commands below
compare both platforms with the first run. The final command reads snapshots
without compiling. It fails on any lost address or new Linux link issue,
even if the total improved. Use `track --platform linux` or
`track --platform windows` to update one platform at a time.

~~~sh
python3 -B tools/xp2/xp2.py track --save after --baseline baseline -j 8
python3 -B tools/xp2/xp2.py wincoverage --prepare-focus --save matches/windows-after.gz
python3 -B tools/xp2/xp2.py compare --fail-on-regression \
  --linux matches/baseline.json.gz matches/after.json.gz \
  --windows matches/windows-baseline.gz matches/windows-after.gz
~~~

Read `matches/linux.diff`, `matches/windows-addresses.csv` and
`matches/current-report/coverage.csv` for individual changes. Pass
`--focused matches/before-layout-focused.csv` to `compare` only when
including that earlier set of extra verified addresses. Rerun `names`
when updating the naming evidence. The report records each name's origin.

## Checks

~~~sh
python3 -B tools/xp2/xp2.py test
python3 -B tools/xp2/xp2.py check_aligned
python3 -B tools/reconstruction/check.py --test tests/GameCore/Player/PlayerGrants.cpp
~~~

The Python tests check the source lists, address index and comparison tools.
The allocation test compiles the integer type checks on Linux and Windows
and runs both executables. The native test command tries standalone linkage
for focused tests and falls back to the Debug archive for game dependencies.
