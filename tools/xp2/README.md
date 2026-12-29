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

To save a comparison between full builds, pass every object changed since
the last full report to `winfocus` together with `--snapshot matches/progress.gz`.
It keeps the full report for other objects and refuses to save if a previously
matched address is missing from the selected objects. Use the resulting file
with `compare --windows`. Each snapshot starts from the last full report.

MSVC can change lambda names when the source path changes. For a single
recompiled file, `winfocus` pairs generated names only when the original and
new object use them identically and uniquely. The DLL data and instruction
checks still apply. After moving the checkout or reorganizing sources, refresh
the callback information from the new full build before comparing files.

~~~sh
python3 -B tools/xp2/xp2.py winevidence --build
python3 -B tools/xp2/xp2.py wininterpolate --build
python3 -B tools/xp2/xp2.py winnames --build
python3 -B tools/xp2/xp2.py wincoverage --prepare-focus
~~~

## Registered functions

[Linux](../../data/ports.tsv) and [Windows](../../data/xp2/windows-ports.tsv)
each record an address, an emitting source, the evidence for that source
and the exact compiler symbol. Each address and each symbol occur once
per platform. A registration says which definition to check. It stays in
the count when the compiler omits it or the generated code differs.

Linux keeps the original 42,127 address and symbol pairs. When several
files compile together, the source identifies their shared object. For an
inline definition, prefer its existing object if it still emits the symbol.
Otherwise use the strong definition or the first weak copy in link order.
Within a group, follow calls from known sources to identify a consumer
where possible. The source can represent the group when callers are
ambiguous. The optimized check uses the original Linux comparison rules,
including a second compilation of affected units for short jumps.

Windows uses the in-scope 2024 address assignments and emitted VS2015
symbols. The DLL has no complete symbol table, so some assignments are
estimates. Check the name evidence in `matches/current-report/coverage.csv`.
Ordinary external functions qualify when the assignment and emitting
object agree. For inline and defaulted methods also require a unique
registered C++ signature in the shared sources. Compiler-generated code,
imports and unresolved aliases stay outside this list. The broader DLL
report continues to check those addresses.

Run these commands after building the objects and preparing the Windows
report. Add `--write` to install the changes after reviewing them. Use
`--focus focus/Player_Influence.cpp.obj` with `ports windows` for a
replacement object. Regenerating the files does not compile the project.

~~~sh
python3 -B tools/xp2/xp2.py ports linux
python3 -B tools/xp2/xp2.py ports windows
python3 -B tools/xp2/xp2.py registered --save matches/linux-rows.gz
~~~

`track` reports Linux registrations alongside whole-library results.
`wincoverage` and `winfocus --snapshot` record Windows registrations.
`compare --fail-on-regression` checks both address sets independently.
A change to registered addresses or symbols requires a new baseline.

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
